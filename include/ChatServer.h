#ifndef CHATSERVER_H
#define CHATSERVER_H

#include "net/TcpServer.h"
#include "net/TcpConnection.h"
#include "net/Timestamp.h"
#include <string>
#include <memory>
#include <boost/asio.hpp>

class ChatService;

class ChatServer
{
public:
    ChatServer(const std::string& ip, uint16_t port);
    ~ChatServer();

    void setConnectionCallback(const ConnectionCallback& cb);
    void setMessageCallback(const MessageCallback& cb);
    void start();
    void run();

private:
    void onConnection(const TcpConnectionPtr& conn);
    void onMessage(const TcpConnectionPtr&, const std::string& msg, Timestamp ts);

    std::unique_ptr<boost::asio::io_context> ioContext_;
    std::unique_ptr<TcpServer> server_;
    std::unique_ptr<ChatService> chatService_;
};

#endif