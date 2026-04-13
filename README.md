# ChatServer - Windows Chat Server

[English](./README.md) | [中文](./README_CN.md)

A lightweight chat server built with C++17, Boost.Asio and MySQL, designed for Windows platform.

## Features

- **User Management**: Registration, login, logout
- **Instant Messaging**: One-to-one private chat
- **Group Chat**: Create groups, join groups, group messaging
- **Friend System**: Add friends
- **Offline Messages**: Store offline messages for later delivery

## Technology Stack

| Layer | Technology |
|-------|------------|
| Language | C++17 |
| Network | Boost.Asio |
| Database | MySQL 8.0 |
| JSON | nlohmann/json |
| Build | CMake + MSVC |

## Quick Start

### Prerequisites

- Windows 10/11 x64
- Visual Studio 2022
- CMake 3.16+
- Boost 1.84+
- MySQL 8.0

### Build

```powershell
cd E:\ChatServer_win
mkdir build
cd build
cmake .. -G "Visual Studio 17 2022"
cmake --build . --config Release
```

### Run

1. Start MySQL:
```powershell
net start mysql
```

2. Run server:
```powershell
cd E:\ChatServer_win\bin\Release
.\ChatServer.exe 0.0.0.0 6000
```

3. Run client (in another terminal):
```powershell
.\ChatClient.exe 127.0.0.1 6000
```

## Client Commands

```
===== Chat Client Menu =====
1. Register (Format: 1 name password)
2. Login (Format: 2 id password)
3. Private Chat (Format: 3 toid message)
4. Create Group (Format: 4 groupname desc)
5. Add Group (Format: 5 groupid)
6. Group Chat (Format: 6 groupid message)
7. Add Friend (Format: 7 friendid)
8. Logout (Format: 8 id)
0. Quit Client
============================
```

## Example Usage

```text
# Register a new user
> 1 zhangsan 123456

# Login
> 2 1 123456

# Send private message to user id 2
> 3 2 Hello!

# Create a group
> 4 mygroup test_description

# Send group message
> 6 1 Hello everyone!
```

## Database Setup

```sql
CREATE DATABASE IF NOT EXISTS chat;
USE chat;

CREATE TABLE IF NOT EXISTS AllUser (
    id INT PRIMARY KEY AUTO_INCREMENT,
    name VARCHAR(50) NOT NULL,
    password VARCHAR(50) NOT NULL,
    state VARCHAR(10) DEFAULT 'offline'
);

CREATE TABLE IF NOT EXISTS AllGroup (
    id INT PRIMARY KEY AUTO_INCREMENT,
    groupname VARCHAR(50) NOT NULL,
    groupdesc VARCHAR(200)
);

CREATE TABLE IF NOT EXISTS GroupUser (
    id INT PRIMARY KEY AUTO_INCREMENT,
    groupid INT NOT NULL,
    userid INT NOT NULL,
    grouprole VARCHAR(20) DEFAULT 'normal'
);

CREATE TABLE IF NOT EXISTS Friend (
    id INT PRIMARY KEY AUTO_INCREMENT,
    userid INT NOT NULL,
    friendid INT NOT NULL
);

CREATE TABLE IF NOT EXISTS OfflineMessage (
    id INT PRIMARY KEY AUTO_INCREMENT,
    userid INT NOT NULL,
    message TEXT NOT NULL
);
```

## Project Structure

```
ChatServer_win/
├── CMakeLists.txt            # Root CMake config
├── main.cpp                  # Server entry point
├── include/                  # Header files
│   ├── public.hpp            # Message type enums
│   ├── ChatServer.h          # Server class
│   ├── ChatService.h         # Business logic
│   ├── db/                   # Database layer
│   ├── model/                # Data models
│   └── net/                  # Network layer
├── src/                      # Source files
│   ├── ChatServer.cpp
│   ├── ChatService.cpp
│   ├── ChatClient.cpp        # Test client
│   ├── db/
│   ├── model/
│   └── net/
├── thirdparty/               # Third-party libraries
│   └── json.hpp
└── bin/Release/              # Compiled executables
    ├── ChatServer.exe
    └── ChatClient.exe
```

## Technical Details

### Architecture

The project follows a three-tier architecture:

1. **Presentation Layer**: ChatServer.exe (server), ChatClient.exe (client)
2. **Business Logic Layer**: ChatService handles all message routing and business logic
3. **Data Layer**: MySQL database + data models

### Network Implementation

Built on Boost.Asio with the following key features:
- Async I/O for high performance
- Write queue mechanism for thread-safe message sending
- Connection lifecycle management
- Timestamp tracking

### Windows Compatibility

- Handles Windows header conflicts (windows.h vs standard library)
- Uses `/utf-8` compile option for Chinese character support
- MySQL connector properly configured for MSVC

## License

MIT License

## Acknowledgments

- Original design based on [muduo](https://github.com/chenshuo/muduo)
- [Boost.Asio](https://www.boost.org/doc/libs/release/doc/html/boost_asio.html)
- [nlohmann/json](https://github.com/nlohmann/json)
