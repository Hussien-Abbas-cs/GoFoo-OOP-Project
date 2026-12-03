/*
Hussien Mohamed Abbas 78250084
Hamza Mohamed Radwan 78250087
Zyad Mohamed Radwan 78250109
Seif Mohamed Hassan 78250121
Adam Sameh Saeed 78250035
*/
/*
this file contains the implementation of the Team class, which represents a football team in the GoFoo system.
 The Team class includes attributes such as team ID, name, captain, maximum size, and an array of player members.
  It provides methods for managing team members, checking team status, and displaying team information.
*/

#include <iostream>
#include <string>
#include "Enums.h"
#include "Player.h"
#include "Captain.h"
#include "Team.h"



// Constructor: builds the team,makes max size bettween 5-11 and adds the captain as first member
Team::Team(int id, const std::string& name, Captain* cap, int mSize)
{
    teamId = id;
    teamName = name;
    captain = cap;

    if (mSize < 5)
        maxSize = 5;
    else if (mSize > 11)
        maxSize = 11;
    else
        maxSize = mSize;

    memberCount = 0;
    memberCapacity = 2;
    members = new Player*[memberCapacity];


    if (captain != nullptr)
    {
        members[memberCount] = captain;
        memberCount++;
    }
}


Team::Team(const Team& other)
{
    teamId = other.teamId;
    teamName = other.teamName;
    captain = other.captain;
    maxSize = other.maxSize;
    memberCount = other.memberCount;
    memberCapacity = other.memberCapacity;

    members = new Player*[memberCapacity];
    for (int i = 0; i < memberCount; i++)
        members[i] = other.members[i];
}


Team::~Team()
{
    delete[] members;
}

// Adds a player; false if null, team full or already a member. Doubles the array when full
bool Team::addMember(Player* p)
{
    if (p == nullptr || isFull() || isMember(p))
        return false;

    // Array is full: allocate double the capacity, copy pointers, delete the old array
    if (memberCount == memberCapacity)
    {
        int newCapacity = memberCapacity * 2;
        Player** newMembers = new Player*[newCapacity];
        for (int i = 0; i < memberCount; i++)
            newMembers[i] = members[i];
        delete[] members;
        members = newMembers;
        memberCapacity = newCapacity;
    }

    members[memberCount] = p;
    memberCount++;
    return true;
}

// Removes a player and shifts the pointers left false if not a member or is the captain
bool Team::removeMember(Player* p)
{
    if (p == nullptr || p == captain)
        return false;

    int index = -1;
    for (int i = 0; i < memberCount; i++)
    {
        if (members[i] == p)
        {
            index = i;
            break;
        }
    }

    if (index == -1)
        return false;

    // Shift everything after the removed player one step to the left
    for (int i = index; i < memberCount - 1; i++)
        members[i] = members[i + 1];

    memberCount--;
    return true;
}

// True when the team reached its maximum size
bool Team::isFull() const
{
    return memberCount >= maxSize;
}

// True when the given player is already in the team
bool Team::isMember(const Player* p) const
{
    for (int i = 0; i < memberCount; i++)
    {
        if (members[i] == p)
            return true;
    }
    return false;
}

int Team::getTeamId() const
{
    return teamId;
}

std::string Team::getTeamName() const
{
    return teamName;
}

Captain* Team::getCaptain() const
{
    return captain;
}

int Team::getMaxSize() const
{
    return maxSize;
}

int Team::getMemberCount() const
{
    return memberCount;
}

Team& Team::operator+=(Player* p)
{
    if (addMember(p))
        p->joinTeam(this);
    return *this;
}

Team& Team::operator-=(Player* p)
{
    if (removeMember(p))
        p->leaveTeam();
    return *this;
}

Team& Team::operator=(const Team& other)
{
    if (this == &other)
        return *this;

    delete[] members;

    teamId = other.teamId;
    teamName = other.teamName;
    captain = other.captain;
    maxSize = other.maxSize;
    memberCount = other.memberCount;
    memberCapacity = other.memberCapacity;

    members = new Player*[memberCapacity];
    for (int i = 0; i < memberCount; i++)
        members[i] = other.members[i];

    return *this;
}

std::ostream& operator<<(std::ostream& out, const Team& team)
{
    out << "Team ID: " << team.teamId << "\n";
    out << "Name: " << team.teamName << "\n";
    out << "Captain: ";
    if (team.captain != nullptr)
        out << team.captain->getName();
    else
        out << "None";
    out << "\n";
    out << "Members: " << team.memberCount << "/" << team.maxSize << "\n";
    for (int i = 0; i < team.memberCount; i++)
        out << "  - " << team.members[i]->getName() << "\n";
    return out;
}