/*
Hussien Mohamed Abbas 78250084
Hamza Mohamed Radwan 78250087
Zyad Mohamed Radwan 78250109
Seif Mohamed Hassan 78250121
Adam Sameh Saeed 78250035
*/
#ifndef USER_H
#define USER_H
#include <iostream>
#include <string>

class User
{
protected:
int userId;
std::string name;
std::string area;
static int totalUsers;
public:
 User();
 User(int userId, const std::string& name, const std::string& area);
 //polymerfizm
virtual ~User();
virtual void displayInfo() const = 0;
virtual std::string getRole() const = 0;

int getUserId() const;
std::string getName() const;
std::string getArea() const;
static int getTotalUsers();
};
#endif