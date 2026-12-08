/*
Hussien Mohamed Abbas 78250084
Hamza Mohamed Radwan 78250087
Zyad Mohamed Radwan 78250109
Seif Mohamed Hassan 78250121
Adam Sameh Saeed 78250035
*/

#include "Captain.h"
#include <iostream>
#include <string>

/*
 This file contains the implementation of the Captain class,
 which is derived from the Player class.
 it represents a captain in a sports team.
*/

// default
Captain::Captain() : Player(), bookingsMade(0) {totalUsers++;}
// converting
Captain::Captain(const Player &p) : Player(p), bookingsMade(0) {totalUsers++;}
// parameterized
Captain::Captain(int userId, const std::string &name, const std::string &area, PlayerPosition position, int bookingsMade) : Player(userId, name, area, position), bookingsMade(bookingsMade) {totalUsers++;}

// Prints the Player information, then the Captain-specific information.
void Captain::displayInfo() const
{
    Player::displayInfo();
    std::cout << "   Role: " << getRole()
              << " | Bookings made: " << bookingsMade << std::endl;
}

// returns the role name of this class.
std::string Captain::getRole() const
{
    return "Captain";
}

// only a Captain may book a pitch.
bool Captain::canBookPitch() const
{
    return true;
}

// Increases the number of bookings made by this captain by one.
void Captain::addBookingMade()
{
    bookingsMade++;
}

int Captain::getBookingsMade() const
{
    return bookingsMade;
}