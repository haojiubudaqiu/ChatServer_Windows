add_library(net
    TcpServer.cpp
    TcpConnection.cpp
    Timestamp.cpp
)

target_link_libraries(net
    Boost::system
    Boost::thread
)