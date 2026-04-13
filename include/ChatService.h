#ifndef CHATSERVICE_H
#define CHATSERVICE_H

#include "net/TcpConnection.h"
#include "net/Timestamp.h"
#include "public.hpp"
#include <map>
#include <functional>
#include <memory>
#include <mutex>
#include <json.hpp>

using json = nlohmann::json;

class ChatService : public std::enable_shared_from_this<ChatService>
{
public:
    using Handler = std::function<void(const TcpConnectionPtr&, const json&, Timestamp)>;
    
    static std::shared_ptr<ChatService> instance();
    
    ChatService();
    ~ChatService();
    
    void handleClientLogin(const TcpConnectionPtr& conn, const json& js, Timestamp ts);
    void handleClientLogout(const TcpConnectionPtr& conn, const json& js, Timestamp ts);
    void handleClientRegister(const TcpConnectionPtr& conn, const json& js, Timestamp ts);
    void handleClientChat(const TcpConnectionPtr& conn, const json& js, Timestamp ts);
    void handleGroupChat(const TcpConnectionPtr& conn, const json& js, Timestamp ts);
    void handleAddFriend(const TcpConnectionPtr& conn, const json& js, Timestamp ts);
    void handleCreateGroup(const TcpConnectionPtr& conn, const json& js, Timestamp ts);
    void handleJoinGroup(const TcpConnectionPtr& conn, const json& js, Timestamp ts);
    void handleQuitGroup(const TcpConnectionPtr& conn, const json& js, Timestamp ts);
    
    Handler getHandler(int msgid);
    void clientCloseException(const TcpConnectionPtr& conn);
    
private:
    std::map<int, Handler> handlers_;
    std::map<int, TcpConnectionPtr> userConnections_;
    std::mutex mutex_;
};

#endif