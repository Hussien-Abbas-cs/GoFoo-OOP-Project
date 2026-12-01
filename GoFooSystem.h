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
#include "TimeSlot.h"

class Player;
class Pitch;
class Team;
class Booking;

class GoFooSystem{
private:
    // Dynamic Arrays
    Player**player;
    Pitch**pitch;
    Team**team;
    Booking**booking;
    // Counters
    int playerCount;
    int pitchCount;
    int teamCount;
    int bookingCount;
    // Capacities
    int playerCapacity;
    int pitchCapacity;
    int teamCapacity;
    int bookingCapacity;
    // Id Counters
    int nextPlayerId;
    int nextPicthId;
    int nextTeamId;
    int nextBookingId;

public:
    // Constructors
    GoFooSystem();
    GoFooSystem(int playerCapacity,int pitchCapacity,int teamCapacity,int bookingCapacity);
    // Destructor
    ~GoFooSystem();
    // Find Functions
    Player* findPlayer(int playerId)const;
    Pitch* findPitch()(int pitchId)const;
    Team* findTeam(int teamId)const;
    Booking* findBooking(int bookingId)const;
    // Player Funtions
    Player* registerPlayer(const std::string& name,const std::string& area,PlayerPosition position, bool isCaptian);
    // Team Functions
    Team* createTeam(int captainId, const std::string& teamName);
    bool joinTeam(int playerId, int teamId);
    bool leaveTeam(int playerId);
    // Booking Functions
    Booking* bookHour(int captainId,int pitchId,const TimeSlot&slot);
    bool cancelBooking(int captainId,int bookingId);
    // Availability
    bool isSlotAvailable(int pitchId,const TimeSlot&slot)const;
    // Display Functions
    void viewPitches() const;
    void viewAllTeam() const;
    void viewBooking() const;
    void displayAllUsers() const;

};
#endif
