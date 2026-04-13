# Windows 聊天服务器项目 - 完整技术解析报告

## 一、项目背景与目标

### 1.1 项目起源

本项目源自一个基于 Linux 平台、使用 muduo 网络库实现的聊天服务器系统。为了适配 Windows 开发环境并实现本地化运行，需要将原有技术栈完全迁移到 Windows 平台。项目目标包括：

- 使用 Boost.Asio 替代 muduo 作为底层网络库
- 移除 Redis 依赖，实现单机可运行版本
- 保留核心业务逻辑（用户、群组、好友、离线消息模型）
- 解决 Windows 环境下的编译问题，特别是 MySQL 和 Boost 的链接
- 提供完整的客户端测试工具

### 1.2 技术演进历程

| 阶段 | 技术栈 | 平台 | 备注 |
|------|--------|------|------|
| 原始版本 | muduo + Redis + MySQL | Linux | 分布式架构 |
| 迁移中期 | Boost.Asio + Redis + MySQL | Windows | 开始引入 Boost.Asio |
| 最终版本 | Boost.Asio + MySQL | Windows | 单机版本，移除 Redis |

---

## 二、架构设计

### 2.1 整体架构

项目采用经典的三层架构设计：

```
┌─────────────────────────────────────────────────────────────┐
│                      表示层 (Presentation)                  │
│  ┌─────────────────────┐    ┌─────────────────────────────┐│
│  │   ChatServer.exe    │    │     ChatClient.exe          ││
│  │  (服务端主程序)      │    │    (测试客户端工具)          ││
│  └─────────────────────┘    └─────────────────────────────┘│
└─────────────────────────────────────────────────────────────┘
                              │
                              ▼
┌─────────────────────────────────────────────────────────────┐
│                      业务逻辑层 (Business Logic)            │
│  ┌─────────────────────────────────────────────────────────┐ │
│  │                    ChatService                         │ │
│  │  - 用户注册/登录处理                                    │ │
│  │  - 单聊消息转发                                        │ │
│  │  - 群组管理（创建/加入/解散）                          │ │
│  │  - 好友添加                                            │ │
│  │  - 离线消息存储                                        │ │
│  └─────────────────────────────────────────────────────────┘ │
└─────────────────────────────────────────────────────────────┘
                              │
                              ▼
┌─────────────────────────────────────────────────────────────┐
│                        数据层 (Data)                        │
│  ┌────────────────┐  ┌────────────────┐  ┌────────────────┐ │
│  │   UserModel    │  │  GroupModel    │  │ FriendModel   │ │
│  │  (用户模型)    │  │  (群组模型)    │  │  (好友模型)   │ │
│  └────────────────┘  └────────────────┘  └────────────────┘ │
│  ┌────────────────┐  ┌────────────────┐                     │
│  │OfflineMsgModel │  │    MySQL       │                     │
│  │ (离线消息模型) │  │   (数据库)     │                     │
│  └────────────────┘  └────────────────┘                     │
└─────────────────────────────────────────────────────────────┘
                              │
                              ▼
┌─────────────────────────────────────────────────────────────┐
│                      网络层 (Network)                       │
│  ┌─────────────────────┐    ┌─────────────────────────────┐│
│  │     TcpServer       │◄──►│    TcpConnection            ││
│  │  (Acceptor管理)     │    │   (连接生命周期管理)          ││
│  └─────────────────────┘    └─────────────────────────────┘│
│                         │                                    │
│                         ▼                                    │
│              ┌─────────────────────┐                        │
│              │   Boost.Asio       │                        │
│              │  (底层网络库)       │                        │
│              └─────────────────────┘                        │
└─────────────────────────────────────────────────────────────┘
```

### 2.2 模块职责说明

#### 2.2.1 网络层 (net/)

| 类名 | 职责 | 关键方法 |
|------|------|----------|
| TcpServer | 负责监听端口、接受新连接、管理所有连接的生命周期 | `start()`, `stop()`, `startAccept()`, `handleAccept()` |
| TcpConnection | 管理单个客户端连接，负责数据的收发和连接状态维护 | `connectEstablished()`, `send()`, `doRead()`, `doWrite()`, `shutdown()`, `forceClose()` |
| Timestamp | 时间戳工具类，提供微秒级时间记录 | `now()`, `microSecondsSinceEpoch()` |

#### 2.2.2 数据模型层 (model/)

| 类名 | 对应表 | 职责 |
|------|--------|------|
| User / UserModel | AllUser | 用户数据的封装和数据库操作（注册、查询、状态更新） |
| Group / GroupModel | AllGroup, GroupUser | 群组创建、成员管理、群组信息查询 |
| GroupUser | GroupUser | 群组成员信息（角色：creator/normal） |
| FriendModel | Friend | 好友关系管理 |
| OfflineMsgModel | OfflineMessage | 离线消息存储与读取 |

#### 2.2.3 数据库层 (db/)

| 类名 | 职责 |
|------|------|
| MySQL | MySQL C API 封装类，提供连接、查询、更新等基础操作 |
| mysql_wrapper.h | 处理 Windows 头文件冲突（重要！） |

#### 2.2.4 业务逻辑层 (ChatService)

ChatService 是整个系统的业务核心，采用**单例模式**：

```cpp
class ChatService : public std::enable_shared_from_this<ChatService> {
public:
    static std::shared_ptr<ChatService> instance();
    // 消息处理入口
    Handler getHandler(int msgid);
    // 具体业务处理
    void handleClientLogin(...);
    void handleClientRegister(...);
    void handleClientChat(...);
    void handleCreateGroup(...);
    void handleJoinGroup(...);
    void handleGroupChat(...);
    void handleAddFriend(...);
    // 连接异常处理
    void clientCloseException(...);
};
```

### 2.3 消息协议设计

所有客户端与服务端之间的通信均使用 **JSON** 格式，消息以 `\n` 作为结束标记。

#### 消息类型枚举 (public.hpp)

```cpp
enum EnMsgType {
    LOGIN_MSG = 1,           // 登录
    LOGIN_MSG_ACK,           // 登录响应
    LOGINOUT_MSG = 3,        // 登出
    REG_MSG = 4,             // 注册
    REG_MSG_ACK,             // 注册响应
    ONE_CHAT_MSG = 6,        // 单聊消息
    ADD_FRIEND_MSG = 7,      // 添加好友
    CREATE_GROUP_MSG = 8,    // 创建群组
    ADD_GROUP_MSG = 9,       // 加入群组
    GROUP_CHAT_MSG = 10      // 群聊消息
};
```

#### 典型消息示例

**注册请求**：
```json
{"msgid":4,"name":"zhangsan","password":"123456"}
```

**注册响应**：
```json
{"msgid":5,"errno":0,"id":8}
```

**登录请求**：
```json
{"msgid":1,"id":8,"password":"123456"}
```

**登录响应（成功）**：
```json
{"msgid":2,"errno":0,"id":8,"name":"zhangsan"}
```

**登录响应（失败）**：
```json
{"msgid":2,"errno":1,"errmsg":"invalid id or password"}
```

**私聊消息**：
```json
{"msgid":6,"id":8,"toid":9,"msg":"Hello!"}
```

**群聊消息**：
```json
{"msgid":10,"id":8,"groupid":1,"msg":"Hello everyone!"}
```

---

## 三、关键技术实现

### 3.1 Boost.Asio 网络编程

#### 3.1.1 TcpServer 实现

TcpServer 负责管理服务端的监听套接字，使用 Boost.Asio 的 `ip::tcp::acceptor`：

```cpp
TcpServer::TcpServer(boost::asio::io_context& ioContext, 
                     const boost::asio::ip::tcp::endpoint& endpoint)
    : ioContext_(ioContext), acceptor_(ioContext, endpoint), started_(false)
{
}
```

关键点：
- `acceptor_` 在构造时直接绑定到指定端口
- `startAccept()` 异步等待新连接
- 每接受一个连接，创建一个新的 `TcpConnection` 对象管理该连接
- 使用递归调用 `startAccept()` 实现连接处理的循环

#### 3.1.2 TcpConnection 实现与写队列机制

这是项目中**最重要的技术难点**，需要特别说明：

**问题背景**：原 muduo 库在多线程环境下直接使用 `async_write` 可能导致数据竞争和连接断开。

**解决方案**：实现写队列机制，确保同一连接的多 次写操作串行执行：

```cpp
class TcpConnection : public std::enable_shared_from_this<TcpConnection> {
private:
    std::deque<std::string> writeBufferQueue_;  // 写队列
    
    void doWrite() {
        boost::asio::async_write(
            socket_,
            boost::asio::buffer(writeBufferQueue_.front()),
            [this, self](boost::system::error_code ec, size_t) {
                if (!ec) {
                    writeBufferQueue_.pop_front();
                    if (!writeBufferQueue_.empty()) {
                        doWrite();  // 队列非空，继续发送
                    }
                } else {
                    handleClose(ec);
                }
            }
        );
    }
    
public:
    void send(const std::string& message) {
        boost::asio::post(ioContext_, [this, self, message]() {
            bool write_in_progress = !writeBufferQueue_.empty();
            writeBufferQueue_.push_back(message + "\n");
            if (!write_in_progress) {
                doWrite();
            }
        });
    }
};
```

**技术要点**：
1. 使用 `boost::asio::post()` 将写操作投递到 io_context 线程安全执行
2. 写队列使用 `std::deque` 存储待发送数据
3. 仅当队列为空时才启动异步写操作
4. 每次写完成后检查队列，非空则继续发送

#### 3.1.3 读数据处理

```cpp
void TcpConnection::doRead() {
    auto self = shared_from_this();
    boost::asio::async_read_until(
        socket_,
        readBuffer_,
        "\n",  // 以换行符作为消息分隔符
        [this, self](boost::system::error_code ec, size_t) {
            if (!ec) {
                std::istream stream(&readBuffer_);
                std::string message;
                std::getline(stream, message);
                // 处理可能存在的 \r
                if (!message.empty() && message.back() == '\r') {
                    message.pop_back();
                }
                
                if (messageCallback_) {
                    messageCallback_(self, message, Timestamp());
                }
                doRead();  // 继续读取下一条消息
            } else {
                handleClose(ec);
            }
        }
    );
}
```

### 3.2 Windows 兼容性处理

#### 3.2.1 头文件冲突解决方案

Windows 头文件 `<windows.h>` 与 C++ 标准库存在大量宏定义冲突：

| 冲突项 | 原因 | 解决方案 |
|--------|------|----------|
| `byte` | Windows 定义与 C++17 `std::byte` 冲突 | `#undef byte` |
| `bool` | C++ 标准库关键字被宏定义 | 设置编译选项 `/utf-8` 规避 |
| `NOMINMAX` | Windows 会定义 min/max 宏 | `#define NOMINMAX` |

**mysql_wrapper.h 处理**：

```cpp
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <winsock2.h>
#include <windows.h>
#ifdef byte
#undef byte
#endif
#ifdef minor
#undef minor
#endif
#ifdef major
#undef major
#endif
#endif

#include <mysql.h>
```

#### 3.2.2 CMake 构建配置

```cmake
if(WIN32)
    add_definitions(-D_WIN32_WINNT=0x0601)
    add_definitions(-D_CRT_SECURE_NO_WARNINGS)
    add_definitions(-DNOMINMAX)
    add_definitions(-D_SILENCE_ALL_MSVC_EXT_CHECKS)
endif()

if(MSVC)
    add_compile_options(/utf-8)
endif()
```

### 3.3 数据库连接管理

每个数据库操作创建一个新的 MySQL 连接（短连接模式）：

```cpp
bool MySQL::connect() {
    _conn = mysql_real_connect(_conn, server.c_str(), user.c_str(), 
                                password.c_str(), dbname.c_str(), 3306, nullptr, 0);
    return _conn != nullptr;
}
```

这种设计虽然效率不高，但简化了连接管理，适合单机场景。

### 3.4 并发安全

使用 `std::mutex` 保护共享数据结构：

```cpp
std::map<int, TcpConnectionPtr> userConnections_;
std::mutex mutex_;

void ChatService::handleClientLogin(...) {
    // ...
    {
        std::lock_guard<std::mutex> lock(mutex_);
        userConnections_[id] = conn;  // 保存登录用户的连接引用
    }
    // ...
}
```

---

## 四、数据库表设计

### 4.1 表结构总览

```sql
-- 用户表
CREATE TABLE AllUser (
    id INT PRIMARY KEY AUTO_INCREMENT,
    name VARCHAR(50) NOT NULL,
    password VARCHAR(50) NOT NULL,
    state VARCHAR(10) DEFAULT 'offline'
);

-- 群组表
CREATE TABLE AllGroup (
    id INT PRIMARY KEY AUTO_INCREMENT,
    groupname VARCHAR(50) NOT NULL,
    groupdesc VARCHAR(200)
);

-- 群成员表
CREATE TABLE GroupUser (
    id INT PRIMARY KEY AUTO_INCREMENT,
    groupid INT NOT NULL,
    userid INT NOT NULL,
    grouprole VARCHAR(20) DEFAULT 'normal'
);

-- 好友关系表
CREATE TABLE Friend (
    id INT PRIMARY KEY AUTO_INCREMENT,
    userid INT NOT NULL,
    friendid INT NOT NULL
);

-- 离线消息表
CREATE TABLE OfflineMessage (
    id INT PRIMARY KEY AUTO_INCREMENT,
    userid INT NOT NULL,
    message TEXT NOT NULL
);
```

### 4.2 ER 关系图

```
┌──────────┐       ┌──────────┐       ┌──────────┐
│ AllUser  │◄────►│  Friend  │◄────►│ AllUser  │
│  (用户)  │       │ (好友)   │       │  (好友)  │
└──────────┘       └──────────┘       └──────────┘
       │
       │
       ▼
┌──────────────┐       ┌────────────┐
│ OfflineMessage│      │ AllGroup  │
│  (离线消息)  │       │  (群组)   │
└──────────────┘       └────────────┘
                              │
                              ▼
                       ┌────────────┐
                       │ GroupUser  │
                       │ (群成员)   │
                       └────────────┘
```

---

## 五、客户端工具实现

### 5.1 设计思路

提供一个命令行客户端，用于测试服务端功能。客户端采用 Boost.Asio 实现，与服务端保持一致的网络框架。

### 5.2 核心代码结构

```cpp
class ChatClient {
    boost::asio::io_context& io_context_;
    tcp::socket socket_;
    std::deque<std::string> write_msgs_;
    
public:
    void write(const std::string& msg);  // 发送消息
    void close();                        // 关闭连接
    
private:
    void doRead();   // 异步读取服务端响应
    void doWrite();  // 异步发送队列消息
};
```

### 5.3 交互菜单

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

---

## 六、编译与部署

### 6.1 环境要求

- Windows 10/11 x64
- Visual Studio 2022 (Community/Professional/Enterprise)
- CMake 3.16+
- Boost 1.84+ (通过 Conan 或预编译版本)
- MySQL 8.0 (安装在 `E:/MYSQL`)

### 6.2 编译步骤

```powershell
# 1. 进入项目目录
cd E:\ChatServer_win

# 2. 创建并进入构建目录
mkdir build
cd build

# 3. 配置 CMake
cmake .. -G "Visual Studio 17 2022" -A x64

# 4. 编译
cmake --build . --config Release
```

### 6.3 部署步骤

1. **启动 MySQL**：
```powershell
net start mysql
```

2. **初始化数据库**（首次运行）：
```powershell
mysql -uroot -p123456 < init.sql
```

3. **运行服务端**：
```powershell
cd E:\ChatServer_win\bin\Release
.\ChatServer.exe 0.0.0.0 6000
```

4. **运行客户端**（可多个实例）：
```powershell
cd E:\ChatServer_win\bin\Release
.\ChatClient.exe 127.0.0.1 6000
```

---

## 七、测试验证

### 7.1 功能测试用例

| 测试场景 | 操作步骤 | 预期结果 |
|----------|----------|----------|
| 用户注册 | `1 zhangsan 123456` | 返回 `{"errno":0,"id":N}` |
| 用户登录 | `2 1 123456` | 返回 `{"errno":0,"id":1,"name":"zhangsan"}` |
| 重复登录 | 同一账号再次登录 | 返回 `{"errno":2,"errmsg":"account already online"}` |
| 私聊消息 | 客户端A: `3 2 Hello` | 客户端B收到 `{"msg":"Hello","msgid":6,...}` |
| 创建群组 | `4 mygroup test` | 成功创建并返回群组ID |
| 群聊消息 | `6 1 Hello group` | 群内所有在线成员收到消息 |
| 用户登出 | `8 1` | 用户状态变更为 offline |

### 7.2 测试结果

所有核心功能已通过实测验证：
- ✅ 用户注册/登录
- ✅ 单聊消息收发
- ✅ 群组创建/加入/群聊
- ✅ 好友添加
- ✅ 离线消息存储
- ✅ 多客户端并发连接
- ✅ 连接断开异常处理

---

## 八、已知问题与限制

1. **密码明文存储**：当前实现中用户密码以明文形式存储在数据库中，生产环境需要添加加密机制。
2. **无 TLS 加密**：所有网络通信均为明文，建议在实际部署时添加 SSL/TLS 层。
3. **单机组部署**：已移除 Redis，不能跨机器同步消息。
4. **无好友验证流程**：添加好友无需对方同意，直接写入数据库。
5. **短连接数据库**：每次数据库操作都创建新连接，高并发场景下性能受限。

---

## 九、代码统计

| 指标 | 数值 |
|------|------|
| 源代码文件 (.cpp) | 12 |
| 头文件 (.h/.hpp) | 17 |
| 总代码行数 (估算) | ~2500 |
| 可执行文件大小 | ~400KB |

---

## 十、附录

### A. 关键配置文件

- `CMakeLists.txt`：根构建配置
- `src/CMakeLists.txt`：源码构建配置
- `src/db/db.cpp`：数据库连接配置（IP、用户名、密码）

### B. 依赖库

| 库 | 版本 | 用途 |
|---|------|------|
| Boost.Asio | 1.84+ | 异步网络编程 |
| Boost.Thread | 1.84+ | 多线程支持 |
| MySQL Connector/C | 8.0 | 数据库连接 |
| nlohmann/json | 3.10+ | JSON 序列化 |

### C. 参考资料

- Boost.Asio 官方文档：https://www.boost.org/doc/libs/release/doc/html/boost_asio.html
- MySQL 8.0 Reference Manual：https://dev.mysql.com/doc/refman/8.0/en/
- muduo GitHub：https://github.com/chenshuo/muduo

---

**文档版本**：v1.0  
**创建日期**：2026-04-13  
**作者**：AI Assistant
