# ChatServer 启动教程

## 方式一：使用Docker运行MySQL和Redis（推荐）

### 1. 启动MySQL和Redis容器

```powershell
# 启动MySQL容器
docker run -d --name chatserver-mysql `
  -e MYSQL_ROOT_PASSWORD=123456 `
  -e MYSQL_DATABASE=chat `
  -p 3306:3306 `
  mysql:8.0

# 启动Redis容器
docker run -d --name chatserver-redis `
  -p 6379:6379 `
  redis:7-alpine
```

### 2. 等待MySQL启动完成（约30秒）

```powershell
# 检查MySQL是否启动成功
docker logs chatserver-mysql

# 等待出现 "ready for connections" 表示启动完成
```

### 3. 创建数据库表

```powershell
# 进入MySQL容器
docker exec -it chatserver-mysql mysql -uroot -p123456

# 在mysql命令行执行:
CREATE DATABASE IF NOT EXISTS chat;
USE chat;

-- 创建用户表
CREATE TABLE IF NOT EXISTS `AllUser` (
  `id` int NOT NULL AUTO_INCREMENT,
  `name` varchar(50) NOT NULL,
  `password` varchar(50) NOT NULL,
  `state` varchar(10) DEFAULT 'offline',
  PRIMARY KEY (`id`)
);

-- 创建离线消息表
CREATE TABLE IF NOT EXISTS `offlinemessage` (
  `userid` int NOT NULL,
  `message` varchar(500) NOT NULL
);

-- 创建好友表
CREATE TABLE IF NOT EXISTS `friend` (
  `userid` int NOT NULL,
  `friendid` int NOT NULL
);

-- 创建群组表
CREATE TABLE IF NOT EXISTS `allgroup` (
  `id` int NOT NULL AUTO_INCREMENT,
  `groupname` varchar(50) NOT NULL,
  `groupdesc` varchar(200) DEFAULT '',
  PRIMARY KEY (`id`)
);

-- 创建群成员表
CREATE TABLE IF NOT EXISTS `groupuser` (
  `groupid` int NOT NULL,
  `userid` int NOT NULL,
  `rolename` varchar(10) DEFAULT 'normal',
  PRIMARY KEY (`groupid`,`userid`)
);

EXIT;
```

### 4. 停止服务

```powershell
# 停止并删除容器（如需）
docker stop chatserver-mysql chatserver-redis
docker rm chatserver-mysql chatserver-redis
```

---

## 方式二：Windows本地安装

### 安装MySQL

1. 下载：https://dev.mysql.com/downloads/installer/
2. 安装时选择 "Server only"
3. 设置 root 密码：123456
4. 启动服务：
```powershell
net start mysql
```

5. 创建数据库：
```powershell
mysql -uroot -p123456
CREATE DATABASE chat;
EXIT;
```

### 安装Redis

1. 下载：https://github.com/tporadowski/redis/releases
2. 解压后运行：
```powershell
redis-server.exe
```

---

## 编译项目

### 使用Docker的Boost镜像编译

```powershell
# 进入项目目录
cd E:\ChatServer_win

# 创建build目录
mkdir build
cd build

# 编译（会自动下载Boost）
cmake .. -G "Visual Studio 17 2022"
cmake --build . --config Release
```

### 直接编译（需要本地安装Boost）

```powershell
cd E:\ChatServer_win
mkdir build
cd build
cmake .. -G "Visual Studio 17 2022"
cmake --build . --config Release
```

---

## 运行服务器

```powershell
cd E:\ChatServer_win\build\bin\Release
.\ChatServer.exe 0.0.0.0 6000
```

---

## 一键启动脚本

创建 `start.bat`：
```batch
@echo off
echo 启动MySQL...
docker start chatserver-mysql 2>nul
echo 启动Redis...
docker start chatserver-redis 2>nul
echo 编译并启动服务器...
cd /d E:\ChatServer_win\build
cmake --build . --config Release
E:\ChatServer_win\build\bin\Release\ChatServer.exe 0.0.0.0 6000
pause
```