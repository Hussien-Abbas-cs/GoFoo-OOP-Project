/*
Hussien Mohamed Abbas 78250084
Hamza Mohamed Radwan 78250087
Zyad Mohamed Radwan 78250109
Seif Mohamed Hassan 78250121
Adam Sameh Saeed 78250035
*/
/*
this file contains the implementation of the Player class, which represents a football player in the GoFoo system.
 The Player class inherits from the User class and includes attributes such as playing position, current team, and matches booked.
  It provides methods for displaying player information, managing team membership, and booking matches.
*/
#include <iostream>
#include "Player.h"
#include "Team.h"
#include "Enums.h"

Player::Player()
    : User(), position(PlayerPosition::GOALKEEPER), currentTeam(nullptr), matchesBooked(0) {totalUsers++;}

Player::Player(int userId, const std::string& name, const std::string& area, PlayerPosition position)
    : User(userId, name, area), position(position), currentTeam(nullptr), matchesBooked(0) {totalUsers++;}
// a displayinfo method that print the userid , name , area , role , position and the team name or "No team".
void Player::displayInfo() const
{
    std::cout << userId << "  " << name << "  " << area << "  " << getRole()
              << "  " << positionToString(position) << "  ";
    if (currentTeam != nullptr)
        std::cout << currentTeam->getTeamName();
    else
        std::cout << "No team";
    std::cout << " Matches: " << matchesBooked << std::endl;
}
//A Method to get the role of the player.
std::string Player::getRole() const { return "Player"; }
//A Method to make sure that the player have a team.
bool Player::hasTeam() const { return currentTeam != nullptr; }
//A Method to join a team Called by Team::operator+=.
void Player::joinTeam(Team* team) { currentTeam = team; }
//A Method to leave the team Called by Team::operator-=.
void Player::leaveTeam() { currentTeam = nullptr; }
//A Method to book a match.
void Player::addMatch() { matchesBooked++; }
// A booking method that normal player cannot book a pitch.
bool Player::canBookPitch() const { return false; }

PlayerPosition Player::getPosition() const { return position; }
Team* Player::getCurrentTeam() const { return currentTeam; }
int Player::getMatchesBooked() const { return matchesBooked; }

void Player::setPosition(PlayerPosition position) { this->position = position; }
void Player::setCurrentTeam(Team* team) { currentTeam = team; }
void Player::setMatchesBooked(int matchesBooked) { this->matchesBooked = matchesBooked; }