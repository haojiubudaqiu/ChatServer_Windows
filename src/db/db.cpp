#include <iostream>
#include <string>
#include "db.h"

static std::string server = "127.0.0.1";
static std::string user = "root";
static std::string password = "123456";
static std::string dbname = "chat";

MySQL::MySQL()
{
    _conn = mysql_init(nullptr);
}

MySQL::~MySQL()
{
    if (_conn) {
        mysql_close(_conn);
    }
}

bool MySQL::connect()
{
    _conn = mysql_real_connect(_conn, server.c_str(), user.c_str(), 
                        password.c_str(), dbname.c_str(), 3306, nullptr, 0);
    return _conn != nullptr;
}

bool MySQL::update(std::string sql)
{
    if (mysql_query(_conn, sql.c_str())) {
        std::cerr << "MySQL update error: " << mysql_error(_conn) << std::endl;
        return false;
    }
    return true;
}

MYSQL_RES* MySQL::query(std::string sql)
{
    if (mysql_query(_conn, sql.c_str())) {
        std::cerr << "MySQL query error: " << mysql_error(_conn) << std::endl;
        return nullptr;
    }
    return mysql_store_result(_conn);
}

MYSQL* MySQL::getConnection()
{
    return _conn;
}