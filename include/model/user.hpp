#ifndef USER_H
#define USER_H

#include <string>
using namespace std;

class User
{
public:
    User(int id = -1, string name = "", string pwd = "", string state = "offline")
        : id_(id), name_(name), pwd_(pwd), state_(state) {}

    void setId(int id) { id_ = id; }
    void setName(string name) { name_ = name; }
    void setPwd(string pwd) { pwd_ = pwd; }
    void setState(string state) { state_ = state; }

    int getId() const { return id_; }
    string getName() const { return name_; }
    string getPwd() const { return pwd_; }
    string getState() const { return state_; }

private:
    int id_;
    string name_;
    string pwd_;
    string state_;
};

#endif