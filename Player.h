/*
Hussien Mohamed Abbas 78250084
Hamza Mohamed Radwan 78250087
Zyad Mohamed Radwan 78250109
Seif Mohamed Hassan 78250121
Adam Sameh Saeed 78250035
*/
#ifndef PLAYER_H
#define PLAYER_H
#include <iostream>
#include <string>
#include "Enums.h"
#include"User.h"

class Team;

class Player : public User
{
private:
    PlayerPosition position; //inherit from enums
    Team* currentTeam;
    int matchesBooked;

public:
    Player();
    Player(int userId,const std::string& name,const std::string& area,
           PlayerPosition position);
// override methods

    void displayInfo() const;//overrid
   std::string getRole() const;//overrid

    bool hasTeam() const;
    void joinTeam(Team* team);
    void leaveTeam();
    void addMatch();

//polymorphim
    virtual bool canBookPitch() const;

    PlayerPosition getPosition() const;
    Team* getCurrentTeam() const;
    int getMatchesBooked() const;

    void setPosition(PlayerPosition position);
    void setCurrentTeam(Team* team);
    void setMatchesBooked(int matchesBooked);
};

#endif
