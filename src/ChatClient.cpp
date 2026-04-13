#include <iostream>
#include <string>
#include <thread>
#include <deque>
#include <sstream>
#include <boost/asio.hpp>
#include "json.hpp"
#include "public.hpp"

using boost::asio::ip::tcp;
using json = nlohmann::json;

class ChatClient {
public:
    ChatClient(boost::asio::io_context& io_context, const std::string& host, const std::string& port)
        : io_context_(io_context), socket_(io_context) 
    {
        tcp::resolver resolver(io_context);
        auto endpoints = resolver.resolve(host, port);
        boost::asio::async_connect(socket_, endpoints,
            [this](boost::system::error_code ec, tcp::endpoint) {
                if (!ec) {
                    std::cout << "Connected to server successfully!" << std::endl;
                    doRead();
                } else {
                    std::cerr << "Connect failed: " << ec.message() << std::endl;
                }
            });
    }

    void write(const std::string& msg) {
        boost::asio::post(io_context_,
            [this, msg]() {
                bool write_in_progress = !write_msgs_.empty();
                write_msgs_.push_back(msg + "\n");
                if (!write_in_progress) {
                    doWrite();
                }
            });
    }

    void close() {
        boost::asio::post(io_context_, [this]() { socket_.close(); });
    }

private:
    void doRead() {
        boost::asio::async_read_until(socket_, boost::asio::dynamic_buffer(read_msg_), "\n",
            [this](boost::system::error_code ec, std::size_t length) {
                if (!ec) {
                    std::string msg = read_msg_.substr(0, length - 1);
                    read_msg_.erase(0, length);
                    
                    if (!msg.empty() && msg.back() == '\r') {
                        msg.pop_back();
                    }

                    std::cout << "\n[Server]: " << msg << "\n> " << std::flush;
                    doRead();
                } else {
                    std::cout << "\nDisconnected from server." << std::endl;
                    socket_.close();
                }
            });
    }

    void doWrite() {
        boost::asio::async_write(socket_,
            boost::asio::buffer(write_msgs_.front()),
            [this](boost::system::error_code ec, std::size_t /*length*/) {
                if (!ec) {
                    write_msgs_.pop_front();
                    if (!write_msgs_.empty()) {
                        doWrite();
                    }
                } else {
                    socket_.close();
                }
            });
    }

    boost::asio::io_context& io_context_;
    tcp::socket socket_;
    std::string read_msg_;
    std::deque<std::string> write_msgs_;
};

void showMenu() {
    std::cout << "===== Chat Client Menu =====" << std::endl;
    std::cout << "1. Register (Format: 1 name password)" << std::endl;
    std::cout << "2. Login (Format: 2 id password)" << std::endl;
    std::cout << "3. Private Chat (Format: 3 toid message)" << std::endl;
    std::cout << "4. Create Group (Format: 4 groupname desc)" << std::endl;
    std::cout << "5. Add Group (Format: 5 groupid)" << std::endl;
    std::cout << "6. Group Chat (Format: 6 groupid message)" << std::endl;
    std::cout << "7. Add Friend (Format: 7 friendid)" << std::endl;
    std::cout << "8. Logout (Format: 8 id)" << std::endl;
    std::cout << "0. Quit Client" << std::endl;
    std::cout << "============================" << std::endl;
}

int main(int argc, char* argv[]) {
    try {
        if (argc != 3) {
            std::cerr << "Usage: ChatClient.exe <host> <port>\n";
            return 1;
        }

        boost::asio::io_context io_context;
        ChatClient client(io_context, argv[1], argv[2]);

        std::thread t([&io_context](){ io_context.run(); });

        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        showMenu();

        std::string line;
        while (true) {
            std::cout << "> ";
            if (!std::getline(std::cin, line)) break;
            if (line.empty()) continue;

            int choice = line[0] - '0';
            std::string args = line.length() > 2 ? line.substr(2) : "";
            std::istringstream iss(args);
            json js;

            if (choice == 0) {
                client.close();
                break;
            } else if (choice == 1) { // Register: 1 name pwd
                std::string name, pwd;
                iss >> name >> pwd;
                js["msgid"] = 4; // REG_MSG is 4 in public.hpp
                js["name"] = name;
                js["password"] = pwd;
            } else if (choice == 2) { // Login: 2 id pwd
                int id;
                std::string pwd;
                iss >> id >> pwd;
                js["msgid"] = 1; // LOGIN_MSG is 1
                js["id"] = id;
                js["password"] = pwd;
            } else if (choice == 3) { // Private Chat: 3 toid msg
                int toid;
                std::string msg;
                iss >> toid;
                std::getline(iss >> std::ws, msg);
                js["msgid"] = 6; // ONE_CHAT_MSG is 6
                js["toid"] = toid;
                js["msg"] = msg;
            } else if (choice == 4) { // Create Group
                std::string name, desc;
                iss >> name;
                std::getline(iss >> std::ws, desc);
                js["msgid"] = 8; // CREATE_GROUP_MSG
                js["groupname"] = name;
                js["groupdesc"] = desc;
            } else if (choice == 5) { // Add Group
                int groupid;
                iss >> groupid;
                js["msgid"] = 9; // ADD_GROUP_MSG
                js["groupid"] = groupid;
            } else if (choice == 6) { // Group Chat
                int groupid;
                std::string msg;
                iss >> groupid;
                std::getline(iss >> std::ws, msg);
                js["msgid"] = 10; // GROUP_CHAT_MSG
                js["groupid"] = groupid;
                js["msg"] = msg;
            } else if (choice == 7) { // Add Friend
                int friendid;
                iss >> friendid;
                js["msgid"] = 7; // ADD_FRIEND_MSG
                js["friendid"] = friendid;
            } else if (choice == 8) { // Logout
                int id;
                iss >> id;
                js["msgid"] = 3; // LOGINOUT_MSG
                js["id"] = id;
            } else {
                std::cout << "Invalid choice!" << std::endl;
                continue;
            }

            if (!js.empty()) {
                client.write(js.dump());
            }
        }

        t.join();
    } catch (std::exception& e) {
        std::cerr << "Exception: " << e.what() << "\n";
    }

    return 0;
}