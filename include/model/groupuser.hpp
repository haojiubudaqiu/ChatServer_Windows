#ifndef GROUPUSER_H
#define GROUPUSER_H

#include "user.hpp"
#include <string>

class GroupUser : public User
{
public:
    void setRole(const std::string& role) { role_ = role; }
    std::string getRole() const { return role_; }

private:
    std::string role_;
};

#endif