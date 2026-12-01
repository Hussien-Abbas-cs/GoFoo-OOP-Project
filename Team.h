/*
Hussien Mohamed Abbas 78250084
Hamza Mohamed Radwan 78250087
Zyad Mohamed Radwan 78250109
Seif Mohamed Hassan 78250121
Adam Sameh Saeed 78250035
*/
#ifndef TEAM_H
#define TEAM_H

#include <iostream>
#include <string>

class Captain;
class Player;

class Team{
private:
    int teamId;
    std::string teamName;
    Captain* captain;
    int maxSize;
    Player** members;
    int memberCount;
    int memberCapacity;

public:
    Team(int id = 0, const std::string& name = "", Captain* cap = nullptr, int mSize = 5);
    Team(const Team& other);
    ~Team();
    //methods for member management and status check
   bool addMember(Player* p);
   bool removeMember(Player* p);
   bool isFull() const;
   bool isMember(const Player* p) const;
   //setters-getters
   int getTeamId() const;
   std::string getTeamName() const;
   Captain* getCaptain() const;
   int getMaxSize() const;
   int getMemberCount() const;
   //overloaded operators
   Team& operator+=(Player* p);
   Team& operator-=(Player* p);
   Team& operator=(const Team& other);
   friend std::ostream& operator<<(std::ostream& out,const Team& team);

};


#endif // TEAM_H
