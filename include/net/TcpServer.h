#ifndef TCPSERVER_H
#define TCPSERVER_H

#include <boost/asio.hpp>
#include <map>
#include <string>
#include <functional>
#include <memory>
#include <vector>

class TcpConnection;
class Timestamp;
class TcpServer;

using ConnectionCallback = std::function<void(const std::shared_ptr<TcpConnection>&)>;
using MessageCallback = std::function<void(const std::shared_ptr<TcpConnection>&, const std::string&, Timestamp)>;
using CloseCallback = std::function<void(const std::shared_ptr<TcpConnection>&)>;

class TcpServer
{
public:
    TcpServer(boost::asio::io_context& ioContext, 
             const boost::asio::ip::tcp::endpoint& endpoint);
    ~TcpServer();

    void setConnectionCallback(const ConnectionCallback& cb) { connectionCallback_ = cb; }
    void setMessageCallback(const MessageCallback& cb) { messageCallback_ = cb; }
    void setThreadNum(int num) { threadNum_ = num; }
    void start();
    void stop();

private:
    void startAccept();
    void handleAccept(const boost::system::error_code& ec, const std::shared_ptr<TcpConnection>& conn);
    void handleClose(const std::shared_ptr<TcpConnection>& conn);
    
    boost::asio::io_context& ioContext_;
    boost::asio::ip::tcp::acceptor acceptor_;
    
    ConnectionCallback connectionCallback_;
    MessageCallback messageCallback_;
    CloseCallback closeCallback_;
    int threadNum_;
    bool started_;
};

#endif