#include "TcpServer.h"
#include "TcpConnection.h"
#include <iostream>

TcpServer::TcpServer(boost::asio::io_context& ioContext, const boost::asio::ip::tcp::endpoint& endpoint)
    : ioContext_(ioContext), acceptor_(ioContext, endpoint), started_(false)
{
}

TcpServer::~TcpServer()
{
    stop();
}

void TcpServer::start()
{
    started_ = true;
    startAccept();
}

void TcpServer::stop()
{
    started_ = false;
    acceptor_.close();
}

void TcpServer::startAccept()
{
    auto connection = std::make_shared<TcpConnection>(ioContext_, boost::asio::ip::tcp::socket(ioContext_));
    
    connection->setConnectionCallback(connectionCallback_);
    connection->setMessageCallback(messageCallback_);
    connection->setCloseCallback([this](const TcpConnectionPtr& conn) {
        handleClose(conn);
    });
    
    acceptor_.async_accept(
        connection->socket(),
        [this, connection](boost::system::error_code ec) {
            handleAccept(ec, connection);
        }
    );
}

void TcpServer::handleAccept(const boost::system::error_code& ec, const std::shared_ptr<TcpConnection>& connection)
{
    if (!ec) {
        connection->connectEstablished();
    }
    
    if (started_) {
        startAccept();
    }
}

void TcpServer::handleClose(const std::shared_ptr<TcpConnection>& conn)
{
    if (connectionCallback_) {
        connectionCallback_(conn);
    }
}