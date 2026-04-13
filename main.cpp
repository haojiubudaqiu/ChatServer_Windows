#include "ChatServer.h"
#include <iostream>
#include <csignal>

std::unique_ptr<ChatServer> g_server;

void signalHandler(int signal)
{
    std::cout << "\nShutting down..." << std::endl;
    if (g_server) {
        g_server.reset();
    }
    exit(0);
}

int main(int argc, char* argv[])
{
    std::signal(SIGINT, signalHandler);
    std::signal(SIGTERM, signalHandler);

    std::string ip = "0.0.0.0";
    uint16_t port = 6000;
    
    if (argc >= 2) ip = argv[1];
    if (argc >= 3) port = std::stoi(argv[2]);

    std::cout << "Starting ChatServer on " << ip << ":" << port << std::endl;
    
    g_server = std::make_unique<ChatServer>(ip, port);
    g_server->start();
    g_server->run();

    return 0;
}