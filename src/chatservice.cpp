#include "ChatService.h"
#include "model/usermodel.hpp"
#include "model/friendmodel.hpp"
#include "model/groupmodel.hpp"
#include "model/offlinemessagemodel.hpp"
#include "db/db.h"
#include <iostream>
#include <sstream>

std::shared_ptr<ChatService> ChatService::instance()
{
    static std::shared_ptr<ChatService> service(new ChatService());
    return service;
}

ChatService::ChatService()
{
    handlers_[LOGIN_MSG] = [this](const TcpConnectionPtr& conn, const json& js, Timestamp ts) {
        handleClientLogin(conn, js, ts);
    };
    handlers_[LOGINOUT_MSG] = [this](const TcpConnectionPtr& conn, const json& js, Timestamp ts) {
        handleClientLogout(conn, js, ts);
    };
    handlers_[REG_MSG] = [this](const TcpConnectionPtr& conn, const json& js, Timestamp ts) {
        handleClientRegister(conn, js, ts);
    };
    handlers_[ONE_CHAT_MSG] = [this](const TcpConnectionPtr& conn, const json& js, Timestamp ts) {
        handleClientChat(conn, js, ts);
    };
    handlers_[ADD_FRIEND_MSG] = [this](const TcpConnectionPtr& conn, const json& js, Timestamp ts) {
        handleAddFriend(conn, js, ts);
    };
    handlers_[CREATE_GROUP_MSG] = [this](const TcpConnectionPtr& conn, const json& js, Timestamp ts) {
        handleCreateGroup(conn, js, ts);
    };
    handlers_[ADD_GROUP_MSG] = [this](const TcpConnectionPtr& conn, const json& js, Timestamp ts) {
        handleJoinGroup(conn, js, ts);
    };
    handlers_[GROUP_CHAT_MSG] = [this](const TcpConnectionPtr& conn, const json& js, Timestamp ts) {
        handleGroupChat(conn, js, ts);
    };
}

ChatService::~ChatService()
{
}

ChatService::Handler ChatService::getHandler(int msgid)
{
    auto it = handlers_.find(msgid);
    if (it != handlers_.end()) {
        return it->second;
    }
    return [msgid](const TcpConnectionPtr&, const json&, Timestamp) {
        std::cerr << "Unknown msgid: " << msgid << std::endl;
    };
}

void ChatService::handleClientLogin(const TcpConnectionPtr& conn, const json& js, Timestamp ts)
{
    int id = js.value("id", 0);
    std::string pwd = js.value("password", "");
    
    json response;
    response["msgid"] = LOGIN_MSG_ACK;
    
    UserModel userModel;
    User user = userModel.query(id);
    
    if (user.getId() == id && user.getPwd() == pwd)
    {
        if (user.getState() == "online")
        {
            response["errno"] = 2;
            response["errmsg"] = "account already online";
        }
        else
        {
            {
                std::lock_guard<std::mutex> lock(mutex_);
                userConnections_[id] = conn;
            }
            
            user.setState("online");
            userModel.updateState(user);
            
            response["errno"] = 0;
            response["id"] = user.getId();
            response["name"] = user.getName();
        }
    }
    else
    {
        response["errno"] = 1;
        response["errmsg"] = "invalid id or password";
    }
    
    conn->send(response.dump());
}

void ChatService::handleClientLogout(const TcpConnectionPtr& conn, const json& js, Timestamp ts)
{
    int userid = js.value("id", 0);
    {
        std::lock_guard<std::mutex> lock(mutex_);
        userConnections_.erase(userid);
    }
    User user(userid, "", "", "offline");
    UserModel userModel;
    userModel.updateState(user);
}

void ChatService::handleClientRegister(const TcpConnectionPtr& conn, const json& js, Timestamp ts)
{
    try {
        std::string name = js.value("name", "");
        std::string pwd = js.value("password", "");
        
        User user;
        user.setName(name);
        user.setPwd(pwd);
        
        UserModel userModel;
        bool success = userModel.insert(user);
        
        json response;
        response["msgid"] = REG_MSG_ACK;
        response["errno"] = success ? 0 : 1;
        if (success) {
            response["id"] = user.getId();
        }
        
        conn->send(response.dump());
    } catch (const std::exception& e) {
        std::cerr << "Exception in handleClientRegister: " << e.what() << std::endl;
    }
}

void ChatService::handleClientChat(const TcpConnectionPtr& conn, const json& js, Timestamp ts)
{
    int toid = js.value("toid", 0);
    {
        std::lock_guard<std::mutex> lock(mutex_);
        auto it = userConnections_.find(toid);
        if (it != userConnections_.end()) {
            it->second->send(js.dump());
            return;
        }
    }
    
    OfflineMsgModel offlineModel;
    offlineModel.insert(toid, js.dump());
}

void ChatService::handleAddFriend(const TcpConnectionPtr& conn, const json& js, Timestamp ts)
{
    int userid = js.value("id", 0);
    int friendid = js.value("friendid", 0);
    
    FriendModel friendModel;
    friendModel.insert(userid, friendid);
}

void ChatService::handleCreateGroup(const TcpConnectionPtr& conn, const json& js, Timestamp ts)
{
    int userid = js.value("id", 0);
    std::string name = js.value("groupname", "");
    std::string desc = js.value("groupdesc", "");
    
    GroupModel groupModel;
    Group group(-1, name, desc);
    if (groupModel.createGroup(group)) {
        groupModel.addGroup(userid, group.getId(), "creator");
    }
}

void ChatService::handleJoinGroup(const TcpConnectionPtr& conn, const json& js, Timestamp ts)
{
    int userid = js.value("id", 0);
    int groupid = js.value("groupid", 0);
    
    GroupModel groupModel;
    groupModel.addGroup(userid, groupid, "normal");
}

void ChatService::handleGroupChat(const TcpConnectionPtr& conn, const json& js, Timestamp ts)
{
    int userid = js.value("id", 0);
    int groupid = js.value("groupid", 0);
    
    GroupModel groupModel;
    std::vector<int> users = groupModel.queryGroupUsers(userid, groupid);
    
    std::lock_guard<std::mutex> lock(mutex_);
    for (int uid : users) {
        auto it = userConnections_.find(uid);
        if (it != userConnections_.end()) {
            it->second->send(js.dump());
        }
    }
}

void ChatService::clientCloseException(const TcpConnectionPtr& conn)
{
    std::lock_guard<std::mutex> lock(mutex_);
    for (auto it = userConnections_.begin(); it != userConnections_.end(); ++it) {
        if (it->second == conn) {
            int userid = it->first;
            userConnections_.erase(it);
            
            User user(userid, "", "", "offline");
            UserModel userModel;
            userModel.updateState(user);
            break;
        }
    }
}