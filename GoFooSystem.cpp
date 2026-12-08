/*
Hussien Mohamed Abbas 78250084
Hamza Mohamed Radwan 78250087
Zyad Mohamed Radwan 78250109
Seif Mohamed Hassan 78250121
Adam Sameh Saeed 78250035
*/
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

// creates a team for a captain who does not already have one (R1, R3).
// Uses dynamic_cast exactly once here to confirm the user is really a Captain.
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

    // keep the captain's own currentTeam pointer in sync, in case Team's
    // constructor only updates its own members array and not the captain
    // object itself
    foundCaptain->joinTeam(newTeam);

    team[teamCount++] = newTeam;
    return newTeam;
}

// a player without a team joins an existing team that still has room (R1, R2)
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

    // Team::operator+= calls addMember() and, on success, player->joinTeam(this)
    *foundTeam += foundPlayer;
    return true;
}

// a non-captain member leaves his current team (R5: the captain cannot leave)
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

    // R5: compare against the team's captain pointer before trying to remove
    if (currentTeam->getCaptain() == dynamic_cast<Captain*>(foundPlayer))
    {
        std::cout << "The captain cannot leave his own team." << std::endl;
        return false;
    }

    // Team::operator-= calls removeMember() and, on success, player->leaveTeam()
    *currentTeam -= foundPlayer;
    return true;
}

// a captain books one hour on a pitch for his team (R4, R6, R7, R8)
Booking* GoFooSystem::bookHour(int captainId, int pitchId, const TimeSlot& slot)
{
    Player* foundPlayer = findPlayer(captainId);
    if (foundPlayer == nullptr)
    {
        std::cout << "No player found with that ID." << std::endl;
        return nullptr;
    }

    // R4: only a captain (canBookPitch() == true) may book, and only for
    // the team he actually captains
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

    // R6: minimum 2 members to book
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

    // R7: valid weekday and hour
    if (!slot.isValid())
    {
        std::cout << "Invalid day or hour for the time slot." << std::endl;
        return nullptr;
    }

    // R8: no double booking of the same pitch at the same slot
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

    // controller coordinates the related-object updates exactly once (A2 rule 7)
    myCaptain->addBookingMade();
    myCaptain->addMatch();

    std::cout << *newBooking << std::endl;
    return newBooking;
}

// a captain cancels one of his team's confirmed bookings (R10)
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

// a pitch/slot pair is available if no CONFIRMED booking already uses it;
// a cancelled booking frees the slot (R8)
bool GoFooSystem::isSlotAvailable(const Pitch* pitchPtr, const TimeSlot& slot) const
{
    for (int i = 0; i < bookingCount; i++)
    {
        if (booking[i]->getStatus() == BookingStatus::CONFIRMED &&
            booking[i]->getPitch() == pitchPtr &&
            booking[i]->getSlot() == slot)
        {
            return false;
        }
    }
    return true;
}

// prints every pitch using Pitch::displayPitch()
void GoFooSystem::viewPitches() const
{
    for (int i = 0; i < pitchCount; i++)
    {
        pitch[i]->displayPitch();
    }
}

// prints every team using Team's friend operator<<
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

// this is the single polymorphism "hook" required by the spec: it takes a
// const User* (so it can receive a Player* or Captain* through slicing-free
// pointer polymorphism) and calls displayInfo() through that base pointer.
// The actual loop over all players (menu option 10, "View All Players") is
// meant to call this once per player, e.g. from main.cpp:
//   for each player found via findPlayer(id): system.displayAllUsers(thatPlayer);
void GoFooSystem::displayAllUsers(const User* user) const
{
    if (user == nullptr)
    {
        std::cout << "No user to display." << std::endl;
        return;
    }
    user->displayInfo();
}