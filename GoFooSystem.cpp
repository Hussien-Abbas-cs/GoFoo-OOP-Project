/*
Hussien Mohamed Abbas 78250084
Hamza Mohamed Radwan 78250087
Zyad Mohamed Radwan 78250109
Seif Mohamed Hassan 78250121
Adam Sameh Saeed 78250035
*/
/*the system that manages all the objects in the game , provides the main interface for interacting with them */
#include "GoFooSystem.h"
#include "Player.h"
#include "Captain.h"
#include "Pitch.h"
#include "Team.h"
#include "Booking.h"
#include <iostream>


GoFooSystem::GoFooSystem()
{
    playerCapacity = 100;
    pitchCapacity = 50;
    teamCapacity = 100;
    bookingCapacity = 300;

    playerCount = 0;
    pitchCount = 0;
    teamCount = 0;
    bookingCount = 0;

    nextPlayerId = 1;
    nextPitchId = 1;
    nextTeamId = 1;
    nextBookingId = 1;

    player = new Player*[playerCapacity];
    pitch = new Pitch*[pitchCapacity];
    team = new Team*[teamCapacity];
    booking = new Booking*[bookingCapacity];

    pitch[pitchCount++] = new Pitch(nextPitchId++, "Maadi Arena", "Maadi", PitchSize::SEVEN, 350.0);
    pitch[pitchCount++] = new Pitch(nextPitchId++, "Nasr City Pitch", "Nasr City", PitchSize::FIVE, 250.0);
    pitch[pitchCount++] = new Pitch(nextPitchId++, "Zamalek Stadium", "Zamalek", PitchSize::ELEVEN, 600.0);
    pitch[pitchCount++] = new Pitch(nextPitchId++, "October Courts", "6th of October", PitchSize::SEVEN, 300.0);
}

GoFooSystem::GoFooSystem(int playercap, int pitchcap, int teamcap, int bookingcap)
{
    playerCapacity = playercap;
    pitchCapacity = pitchcap;
    teamCapacity = teamcap;
    bookingCapacity = bookingcap;

    playerCount = 0;
    pitchCount = 0;
    teamCount = 0;
    bookingCount = 0;

    nextPlayerId = 1;
    nextPitchId = 1;
    nextTeamId = 1;
    nextBookingId = 1;

    player = new Player*[playerCapacity];
    pitch = new Pitch*[pitchCapacity];
    team = new Team*[teamCapacity];
    booking = new Booking*[bookingCapacity];

    
    if (pitchCapacity >= 4)
    {
        pitch[pitchCount++] = new Pitch(nextPitchId++, "Maadi Arena", "Maadi", PitchSize::SEVEN, 350.0);
        pitch[pitchCount++] = new Pitch(nextPitchId++, "Nasr City Pitch", "Nasr City", PitchSize::FIVE, 250.0);
        pitch[pitchCount++] = new Pitch(nextPitchId++, "Zamalek Stadium", "Zamalek", PitchSize::ELEVEN, 600.0);
        pitch[pitchCount++] = new Pitch(nextPitchId++, "October Courts", "6th of October", PitchSize::SEVEN, 300.0);
    }
}

// destructor: deletes every object the system owns (players, pitches, teams, bookings), then deletes the four arrays themselves. 
//Teams and Bookings only hold non-owning pointers to Players/Pitches, so deleting players/pitches here does not double-delete anything.
GoFooSystem::~GoFooSystem()
{
    for (int i = 0; i < playerCount; i++)
    {
        delete player[i];
    }
    for (int i = 0; i < pitchCount; i++)
    {
        delete pitch[i];
    }
    for (int i = 0; i < teamCount; i++)
    {
        delete team[i];
    }
    for (int i = 0; i < bookingCount; i++)
    {
        delete booking[i];
    }

    delete[] player;
    delete[] pitch;
    delete[] team;
    delete[] booking;
}

// The find methodes returns nullptr if object not found   
Player* GoFooSystem::findPlayer(int playerId) const
{
    for (int i = 0; i < playerCount; i++)
    {
        if (player[i]->getUserId() == playerId)
        {
            return player[i];
        }
    }
    return nullptr;
}

Pitch* GoFooSystem::findPitch(int pitchId) const
{
    for (int i = 0; i < pitchCount; i++)
    {
        if (pitch[i]->getPitchId() == pitchId)
        {
            return pitch[i];
        }
    }
    return nullptr;
}

Team* GoFooSystem::findTeam(int teamId) const
{
    for (int i = 0; i < teamCount; i++)
    {
        if (team[i]->getTeamId() == teamId)
        {
            return team[i];
        }
    }
    return nullptr;
}

Booking* GoFooSystem::findBooking(int bookingId) const
{
    for (int i = 0; i < bookingCount; i++)
    {
        if (booking[i]->getBookingId() == bookingId)
        {
            return booking[i];
        }
    }
    return nullptr;
}

// methods that checks if player count less than player capacity then calls the constructor of player or captain.   
Player* GoFooSystem::registerPlayer(const std::string& name, const std::string& area,PlayerPosition position, bool isCaptain)
{
    if (playerCount >= playerCapacity)
    {
        std::cout << "Cannot register: the system is full." << std::endl;
        return nullptr;
    }

    int newId = nextPlayerId++;
    Player* newPlayer = nullptr;

    if (isCaptain)
    {
        newPlayer = new Captain(newId, name, area, position);
    }
    else
    {
        newPlayer = new Player(newId, name, area, position);
    }

    player[playerCount++] = newPlayer;
    return newPlayer;
}

// methode that checks if the player is a captain, if he has a team, and if the team size is valid, then creates a new team and adds it to the system.
Team* GoFooSystem::createTeam(int captainId, const std::string& teamName, int maxSize)
{
    Player* foundPlayer = findPlayer(captainId);
    if (foundPlayer == nullptr)
    {
        std::cout << "No player found with that ID." << std::endl;
        return nullptr;
    }

    Captain* foundCaptain = dynamic_cast<Captain*>(foundPlayer);
    if (foundCaptain == nullptr)
    {
        std::cout << "Only a captain can create a team." << std::endl;
        return nullptr;
    }

    if (foundCaptain->hasTeam())
    {
        std::cout << "This captain already has a team." << std::endl;
        return nullptr;
    }

    if (maxSize < 5 || maxSize > 11)
    {
        std::cout << "Team size must be between 5 and 11." << std::endl;
        return nullptr;
    }

    if (teamCount >= teamCapacity)
    {
        std::cout << "Cannot create team: the system is full." << std::endl;
        return nullptr;
    }

    int newId = nextTeamId++;
    Team* newTeam = new Team(newId, teamName, foundCaptain, maxSize);

    foundCaptain->joinTeam(newTeam);

    team[teamCount++] = newTeam;
    return newTeam;
}

// method that checks if the player and team exist, if the player is already in a team, and if the team is full, then adds the player to the team.
bool GoFooSystem::joinTeam(int playerId, int teamId)
{
    Player* foundPlayer = findPlayer(playerId);
    Team* foundTeam = findTeam(teamId);

    if (foundPlayer == nullptr || foundTeam == nullptr)
    {
        std::cout << "Player or team not found." << std::endl;
        return false;
    }

    if (foundPlayer->hasTeam())
    {
        std::cout << "This player is already in a team." << std::endl;
        return false;
    }

    if (foundTeam->isFull())
    {
        std::cout << "This team is full." << std::endl;
        return false;
    }

    
    *foundTeam += foundPlayer;
    return true;
}

// method that checks if the player exists, if the player is in a team, and if the player is the captain of the team, then removes the player from the team.
bool GoFooSystem::leaveTeam(int playerId)
{
    Player* foundPlayer = findPlayer(playerId);
    if (foundPlayer == nullptr)
    {
        std::cout << "No player found with that ID." << std::endl;
        return false;
    }

    if (!foundPlayer->hasTeam())
    {
        std::cout << "This player is not in a team." << std::endl;
        return false;
    }

    Team* currentTeam = foundPlayer->getCurrentTeam();


    if (currentTeam->getCaptain() == dynamic_cast<Captain*>(foundPlayer))
    {
        std::cout << "The captain cannot leave his own team." << std::endl;
        return false;
    }

    
    *currentTeam -= foundPlayer;
    return true;
}

// method that checks if the player is a captain, if he has a team, and if the team size is valid, then creates a new booking and adds it to the system.
Booking* GoFooSystem::bookHour(int captainId, int pitchId, const TimeSlot& slot)
{
    Player* foundPlayer = findPlayer(captainId);
    if (foundPlayer == nullptr)
    {
        std::cout << "No player found with that ID." << std::endl;
        return nullptr;
    }

    if (!foundPlayer->canBookPitch())
    {
        std::cout << "Only a captain can book a pitch." << std::endl;
        return nullptr;
    }

    Team* myTeam = foundPlayer->getCurrentTeam();
    Captain* myCaptain = dynamic_cast<Captain*>(foundPlayer);
    if (myTeam == nullptr || myTeam->getCaptain() != myCaptain)
    {
        std::cout << "You must be the captain of a team to book." << std::endl;
        return nullptr;
    }

    if (myTeam->getMemberCount() < 2)
    {
        std::cout << "The team needs at least 2 members to book a pitch." << std::endl;
        return nullptr;
    }

    Pitch* foundPitch = findPitch(pitchId);
    if (foundPitch == nullptr)
    {
        std::cout << "No pitch found with that ID." << std::endl;
        return nullptr;
    }

    if (!slot.isValid())
    {
        std::cout << "Invalid day or hour for the time slot." << std::endl;
        return nullptr;
    }

    
    if (!isSlotAvailable(foundPitch, slot))
    {
        std::cout << "This pitch is already booked for that time slot." << std::endl;
        return nullptr;
    }

    if (bookingCount >= bookingCapacity)
    {
        std::cout << "Cannot book: the system is full." << std::endl;
        return nullptr;
    }

    int newId = nextBookingId++;
    Booking* newBooking = new Booking(newId, myTeam, foundPitch, slot);
    booking[bookingCount++] = newBooking;

    
    myCaptain->addBookingMade();
    myCaptain->addMatch();

    std::cout << *newBooking << std::endl;
    return newBooking;
}

// method that checks if the player is a captain, if he has a team, and if the booking exists and belongs to his team, then cancels the booking.
bool GoFooSystem::cancelBooking(int captainId, int bookingId)
{
    Player* foundPlayer = findPlayer(captainId);
    if (foundPlayer == nullptr)
    {
        std::cout << "No player found with that ID." << std::endl;
        return false;
    }

    Captain* foundCaptain = dynamic_cast<Captain*>(foundPlayer);
    if (foundCaptain == nullptr)
    {
        std::cout << "Only a captain can cancel a booking." << std::endl;
        return false;
    }

    Booking* foundBooking = findBooking(bookingId);
    if (foundBooking == nullptr)
    {
        std::cout << "No booking found with that ID." << std::endl;
        return false;
    }

    if (foundBooking->getStatus() != BookingStatus::CONFIRMED)
    {
        std::cout << "Only a confirmed booking can be cancelled." << std::endl;
        return false;
    }

    if (foundBooking->getTeam()->getCaptain() != foundCaptain)
    {
        std::cout << "Only the captain of that team can cancel this booking." << std::endl;
        return false;
    }

    foundBooking->cancel();
    return true;
}

// method that checks if the pitch is already booked for the given time slot by iterating through all bookings and checking if any confirmed booking matches the pitch and time slot.
bool GoFooSystem::isSlotAvailable(const Pitch* pitchPtr, const TimeSlot& slot) const
{
    for (int i = 0; i < bookingCount; i++)
    {
        if (booking[i]->getStatus() == BookingStatus::CONFIRMED && booking[i]->getPitch() == pitchPtr &&booking[i]->getSlot() == slot)
        {
            return false;
        }
    }
    return true;
}

// method that iterates through all pitches and calls their displayPitch() method to print their information.
void GoFooSystem::viewPitches() const
{
    for (int i = 0; i < pitchCount; i++)
    {
        pitch[i]->displayPitch();
    }
}

// method that iterates through all teams and uses the overloaded operator<< to print their information.
void GoFooSystem::viewAllTeams() const
{
    for (int i = 0; i < teamCount; i++)
    {
        std::cout << *team[i] << std::endl;
    }
}

// prints every booking using Booking's friend operator<<
void GoFooSystem::viewBookings() const
{
    for (int i = 0; i < bookingCount; i++)
    {
        std::cout << *booking[i] << std::endl;
    }
}

// method that checks if the user pointer is not null, then calls the displayInfo() method of the User object to print its information.
void GoFooSystem::displayAllUsers(const User* user) const
{
    if (user == nullptr)
    {
        std::cout << "No user to display." << std::endl;
        return;
    }
    user->displayInfo();
}