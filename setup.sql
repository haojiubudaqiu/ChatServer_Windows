-- 创建chat数据库和表
CREATE DATABASE IF NOT EXISTS chat;
USE chat;

-- 用户表
CREATE TABLE IF NOT EXISTS `AllUser` (
  `id` int NOT NULL AUTO_INCREMENT,
  `name` varchar(50) NOT NULL,
  `password` varchar(50) NOT NULL,
  `state` varchar(10) DEFAULT 'offline',
  PRIMARY KEY (`id`)
);

-- 离线消息表
CREATE TABLE IF NOT EXISTS `offlinemessage` (
  `userid` int NOT NULL,
  `message` varchar(500) NOT NULL
);

-- 好友表
CREATE TABLE IF NOT EXISTS `friend` (
  `userid` int NOT NULL,
  `friendid` int NOT NULL
);

-- 群组表
CREATE TABLE IF NOT EXISTS `allgroup` (
  `id` int NOT NULL AUTO_INCREMENT,
  `groupname` varchar(50) NOT NULL,
  `groupdesc` varchar(200) DEFAULT '',
  PRIMARY KEY (`id`)
);

-- 群成员表
CREATE TABLE IF NOT EXISTS `groupuser` (
  `groupid` int NOT NULL,
  `userid` int NOT NULL,
  `rolename` varchar(10) DEFAULT 'normal',
  PRIMARY KEY (`groupid`,`userid`)
);