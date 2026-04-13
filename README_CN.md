# ChatServer - Windows 聊天服务器

[English](./README.md) | [中文](./README_CN.md)

一个基于 C++17、Boost.Asio 和 MySQL 构建的轻量级聊天服务器，专为 Windows 平台设计。

## 功能特性

- **用户管理**：注册、登录、登出
- **即时通讯**：一对一私聊
- **群组聊天**：创建群组、加入群组、群组消息
- **好友系统**：添加好友
- **离线消息**：存储离线消息

## 技术栈

| 层级 | 技术 |
|------|------|
| 编程语言 | C++17 |
| 网络库 | Boost.Asio |
| 数据库 | MySQL 8.0 |
| JSON | nlohmann/json |
| 构建工具 | CMake + MSVC |

## 快速开始

### 环境要求

- Windows 10/11 x64
- Visual Studio 2022
- CMake 3.16+
- Boost 1.84+
- MySQL 8.0

### 编译步骤

```powershell
cd E:\ChatServer_win
mkdir build
cd build
cmake .. -G "Visual Studio 17 2022"
cmake --build . --config Release
```

### 运行

1. 启动 MySQL：
```powershell
net start mysql
```

2. 启动服务器：
```powershell
cd E:\ChatServer_win\bin\Release
.\ChatServer.exe 0.0.0.0 6000
```

3. 启动客户端（在另一个终端）：
```powershell
.\ChatClient.exe 127.0.0.1 6000
```

## 客户端命令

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

## 使用示例

```text
# 注册新用户
> 1 zhangsan 123456

# 登录
> 2 1 123456

# 发送私聊消息给用户 ID 2
> 3 2 Hello!

# 创建群组
> 4 mygroup test_description

# 发送群组消息
> 6 1 Hello everyone!
```

## 数据库初始化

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

## 项目结构

```
ChatServer_win/
├── CMakeLists.txt            # CMake 构建配置
├── main.cpp                  # 服务端入口
├── include/                  # 头文件
│   ├── public.hpp            # 消息类型枚举
│   ├── ChatServer.h          # 服务器类
│   ├── ChatService.h         # 业务逻辑
│   ├── db/                   # 数据库层
│   ├── model/                # 数据模型
│   └── net/                  # 网络层
├── src/                      # 源代码
│   ├── ChatServer.cpp
│   ├── ChatService.cpp
│   ├── ChatClient.cpp        # 测试客户端
│   ├── db/
│   ├── model/
│   └── net/
├── thirdparty/               # 第三方库
│   └── json.hpp
└── bin/Release/              # 编译产物
    ├── ChatServer.exe
    └── ChatClient.exe
```

## 技术细节

### 架构设计

项目采用经典的三层架构：

1. **表示层**：ChatServer.exe（服务器）、ChatClient.exe（客户端）
2. **业务逻辑层**：ChatService 处理所有消息路由和业务逻辑
3. **数据层**：MySQL 数据库 + 数据模型

### 网络实现

基于 Boost.Asio 构建，具有以下关键特性：
- 异步 I/O，高性能
- 写队列机制，线程安全的消息发送
- 连接生命周期管理
- 时间戳追踪

### Windows 兼容性

- 处理 Windows 头文件冲突（windows.h vs 标准库）
- 使用 `/utf-8` 编译选项支持中文字符
- MySQL 连接器正确配置用于 MSVC

## 许可证

MIT License

## 致谢

- 原始设计基于 [muduo](https://github.com/chenshuo/muduo)
- [Boost.Asio](https://www.boost.org/doc/libs/release/doc/html/boost_asio.html)
- [nlohmann/json](https://github.com/nlohmann/json)
