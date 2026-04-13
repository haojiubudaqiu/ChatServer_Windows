#include "ChatServer.h"
#include "ChatService.h"
#include <iostream>
#include <functional>

ChatServer::ChatServer(const std::string& ip, uint16_t port)
    : ioContext_(std::make_unique<boost::asio::io_context>())
{
    boost::asio::ip::tcp::endpoint endpoint(boost::asio::ip::address::from_string(ip), port);
    server_ = std::make_unique<TcpServer>(*ioContext_, endpoint);
    
    server_->setConnectionCallback([this](const TcpConnectionPtr& conn) {
        onConnection(conn);
    });
    
    server_->setMessageCallback([this](const TcpConnectionPtr& conn, const std::string& msg, Timestamp ts) {
        onMessage(conn, msg, ts);
    });
    
    chatService_ = std::make_unique<ChatService>();
}

ChatServer::~ChatServer()
{
    server_->stop();
}

void ChatServer::start()
{
    server_->start();
    std::cout << "ChatServer started on port 6000" << std::endl;
}

void ChatServer::run()
{
    ioContext_->run();
}

void ChatServer::onConnection(const TcpConnectionPtr& conn)
{
    // std::cout << "Connection state changed: " << conn->name() << std::endl;
    // We only have connectEstablished callback passing here. If we need to know when it disconnects,
    // we should let ChatService know.
    if (!conn->socket().is_open()) {
        ChatService::instance()->clientCloseException(conn);
    }
}

void ChatServer::onMessage(const TcpConnectionPtr& conn, const std::string& msg, Timestamp ts)
{
    std::cout << "Received: " << msg << std::endl;
    try {
        json js = json::parse(msg);
        auto handler = ChatService::instance()->getHandler(js["msgid"].get<int>());
        handler(conn, js, ts);
    } catch (const std::exception& e) {
        std::cerr << "Message processing error: " << e.what() << " msg: " << msg << std::endl;
    }
}