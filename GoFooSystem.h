/*
Hussien Mohamed Abbas 78250084
Hamza Mohamed Radwan 78250087
Zyad Mohamed Radwan 78250109
Seif Mohamed Hassan 78250121
Adam Sameh Saeed 78250035
*/
#ifndef GOFOOSYSTEM_H
#define GOFOOSYSTEM_H

#include <string>
#include "Enums.h"
#include "TimeSlot.h"
#include "User.h"

class Player;
class Pitch;
class Team;
class Booking;

class GoFooSystem{
private:
    
    Player**player;
    Pitch**pitch;
    Team**team;
    Booking**booking;
    
    int playerCount;
    int pitchCount;
    int teamCount;
    int bookingCount;
    
    int playerCapacity;
    int pitchCapacity;
    int teamCapacity;
    int bookingCapacity;
    
    int nextPlayerId;
    int nextPitchId;
    int nextTeamId;
    int nextBookingId;

public:
  
    GoFooSystem();
    GoFooSystem(int playercap,int pitchcap,int teamcap,int bookingcap);
   
    ~GoFooSystem();
    
    Player* findPlayer(int playerId)const;
    Pitch* findPitch(int pitchId)const;
    Team* findTeam(int teamId)const;
    Booking* findBooking(int bookingId)const;
    
    Player* registerPlayer(const std::string& name,const std::string& area,PlayerPosition position, bool isCaptain);
    
    Team* createTeam(int captainId, const std::string& teamName,int maxSize);
    bool joinTeam(int playerId, int teamId);
    bool leaveTeam(int playerId);
    
    Booking* bookHour(int captainId,int pitchId,const TimeSlot&slot);
    bool cancelBooking(int captainId,int bookingId);
    
    bool isSlotAvailable(const Pitch* pitch,const TimeSlot&slot)const;
    
    void viewPitches() const;
    void viewAllTeams() const;
    void viewBookings() const;
    void displayAllUsers(const User*) const;

};
#endif
