set(NET_SOURCES
    ${CMAKE_SOURCE_DIR}/src/net/TcpServer.cpp
    ${CMAKE_SOURCE_DIR}/src/net/TcpConnection.cpp
    ${CMAKE_SOURCE_DIR}/src/net/Timestamp.cpp
)

set(MODEL_SOURCES
    ${CMAKE_SOURCE_DIR}/src/model/usermodel.cpp
    ${CMAKE_SOURCE_DIR}/src/model/friendmoel.cpp
    ${CMAKE_SOURCE_DIR}/src/model/groupmodel.cpp
    ${CMAKE_SOURCE_DIR}/src/model/offlinemessagemodel.cpp
)

set(DB_SOURCES
    ${CMAKE_SOURCE_DIR}/src/db/db.cpp
)

set(MAIN_SOURCES
    ${CMAKE_SOURCE_DIR}/main.cpp
    ${CMAKE_SOURCE_DIR}/src/ChatServer.cpp
    ${CMAKE_SOURCE_DIR}/src/ChatService.cpp
)

add_executable(ChatServer 
    ${MAIN_SOURCES}
    ${NET_SOURCES}
    ${MODEL_SOURCES}
    ${DB_SOURCES}
)

add_executable(ChatClient
    ${CMAKE_SOURCE_DIR}/src/ChatClient.cpp
)

target_include_directories(ChatServer PRIVATE 
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/include/net
    ${CMAKE_SOURCE_DIR}/include/model
    ${CMAKE_SOURCE_DIR}/include/db
    ${CMAKE_SOURCE_DIR}/thirdparty
    ${MYSQL_INCLUDE_DIR}
)

target_include_directories(ChatClient PRIVATE 
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/thirdparty
)

target_link_libraries(ChatServer 
    Boost::system
    Boost::thread
    ${MYSQL_LIBRARY}
    ws2_32
    advapi32
)

target_link_libraries(ChatClient
    Boost::system
    Boost::thread
    ws2_32
    advapi32
)