#ifndef TCPCONNECTION_H
#define TCPCONNECTION_H

#include <boost/asio.hpp>
#include <memory>
#include <string>
#include <functional>
#include <deque>
#include "Timestamp.h"

class TcpConnection;
using TcpConnectionPtr = std::shared_ptr<TcpConnection>;

using ConnectionCallback = std::function<void(const TcpConnectionPtr&)>;
using MessageCallback = std::function<void(const TcpConnectionPtr&, const std::string&, Timestamp)>;
using CloseCallback = std::function<void(const TcpConnectionPtr&)>;

class TcpConnection : public std::enable_shared_from_this<TcpConnection>
{
public:
    TcpConnection(boost::asio::io_context& ioContext, boost::asio::ip::tcp::socket socket);
    ~TcpConnection();

    void setConnectionCallback(const ConnectionCallback& cb) { connectionCallback_ = cb; }
    void setMessageCallback(const MessageCallback& cb) { messageCallback_ = cb; }
    void setCloseCallback(const CloseCallback& cb) { closeCallback_ = cb; }

    void connectEstablished();
    void send(const std::string& message);
    void shutdown();
    void forceClose();

    boost::asio::ip::tcp::socket& socket() { return socket_; }
    const std::string& name() const { return name_; }
    void setName(const std::string& name) { name_ = name; }

private:
    void doRead();
    void doWrite();
    void handleClose(const boost::system::error_code& ec);

    boost::asio::io_context& ioContext_;
    boost::asio::ip::tcp::socket socket_;
    boost::asio::streambuf readBuffer_;
    std::deque<std::string> writeBufferQueue_;
    std::string name_;

    ConnectionCallback connectionCallback_;
    MessageCallback messageCallback_;
    CloseCallback closeCallback_;

    enum State { kConnecting, kConnected, kDisconnecting };
    State state_;
};

#endif