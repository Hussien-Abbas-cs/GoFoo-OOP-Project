/*
Hussien Mohamed Abbas 78250084
Hamza Mohamed Radwan 78250087
Zyad Mohamed Radwan 78250109
Seif Mohamed Hassan 78250121
Adam Sameh Saeed 78250035
*/

//this file contains the implementation of the User class, which is an abstract base class for different types of users in the GoFooSystem.

#include "User.h"

int User::totalUsers = 0;


User::User()
{
    userId = 0;
    name = "";
    area = "";
    totalUsers++;
}


User::User(int userId, const std::string& name, const std::string& area)
{
    this->userId = userId;
    this->name = name;
    this->area = area;
    totalUsers++;
}


User::~User()
{
}


int User::getUserId() const
{
    return userId;
}

std::string User::getName() const
{
    return name;
}

std::string User::getArea() const
{
    return area;
}


int User::getTotalUsers()
{
    return totalUsers;
}