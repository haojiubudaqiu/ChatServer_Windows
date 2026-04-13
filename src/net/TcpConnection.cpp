#include "TcpConnection.h"
#include <iostream>

static uint64_t g_connId = 0;

TcpConnection::TcpConnection(boost::asio::io_context& ioContext, boost::asio::ip::tcp::socket socket)
    : ioContext_(ioContext), socket_(std::move(socket)), state_(kConnecting)
{
    name_ = "conn-" + std::to_string(++g_connId);
}

TcpConnection::~TcpConnection()
{
    std::cout << "~TcpConnection: " << name_ << std::endl;
}

void TcpConnection::connectEstablished()
{
    state_ = kConnected;
    if (connectionCallback_) {
        connectionCallback_(shared_from_this());
    }
    doRead();
}

void TcpConnection::doRead()
{
    auto self = shared_from_this();
    boost::asio::async_read_until(
        socket_,
        readBuffer_,
        "\n",
        [this, self](boost::system::error_code ec, size_t) {
            if (!ec) {
                std::istream stream(&readBuffer_);
                std::string message;
                std::getline(stream, message);
                if (!message.empty() && message.back() == '\r') {
                    message.pop_back();
                }
                
                if (messageCallback_) {
                    messageCallback_(self, message, Timestamp());
                }
                doRead();
            } else {
                handleClose(ec);
            }
        }
    );
}

void TcpConnection::send(const std::string& message)
{
    if (state_ == kConnected) {
        auto self = shared_from_this();
        boost::asio::post(ioContext_, [this, self, message]() {
            bool write_in_progress = !writeBufferQueue_.empty();
            writeBufferQueue_.push_back(message + "\n");
            if (!write_in_progress) {
                doWrite();
            }
        });
    }
}

void TcpConnection::doWrite()
{
    auto self = shared_from_this();
    boost::asio::async_write(
        socket_,
        boost::asio::buffer(writeBufferQueue_.front()),
        [this, self](boost::system::error_code ec, size_t) {
            if (!ec) {
                writeBufferQueue_.pop_front();
                if (!writeBufferQueue_.empty()) {
                    doWrite();
                }
            } else {
                handleClose(ec);
            }
        }
    );
}

void TcpConnection::shutdown()
{
    if (state_ == kConnected) {
        state_ = kDisconnecting;
        boost::system::error_code ec;
        socket_.shutdown(boost::asio::ip::tcp::socket::shutdown_send, ec);
    }
}

void TcpConnection::forceClose()
{
    if (state_ == kConnected || state_ == kDisconnecting) {
        state_ = kDisconnecting;
        handleClose(boost::system::error_code());
    }
}

void TcpConnection::handleClose(const boost::system::error_code& ec)
{
    if (state_ == kConnected || state_ == kDisconnecting) {
        state_ = kDisconnecting;
        if (closeCallback_) {
            closeCallback_(shared_from_this());
        }
        boost::system::error_code err;
        socket_.close(err);
    }
}