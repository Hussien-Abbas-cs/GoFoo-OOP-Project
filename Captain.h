/*
Hussien Mohamed Abbas 78250084
Hamza Mohamed Radwan 78250087
Zyad Mohamed Radwan 78250109
Seif Mohamed Hassan 78250121
Adam Sameh Saeed 78250035
*/

#ifndef CAPTAIN_H
#define CAPTAIN_H
#include "Player.h"

class Captain : public Player
{

private:
    int bookingsMade;

public:
    Captain();
    Captain(const Player &p);
    Captain(int userId, const std::string &name, const std::string &area, PlayerPosition position, int bookingsMade = 0);

    void displayInfo() const;
    std::string getRole() const;
    bool canBookPitch() const;

    void addBookingMade();

    int getBookingsMade() const;
};

#endif