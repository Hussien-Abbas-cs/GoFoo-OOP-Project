/*
Hussien Mohamed Abbas 78250084
Hamza Mohamed Radwan 78250087
Zyad Mohamed Radwan 78250109
Seif Mohamed Hassan 78250121
Adam Sameh Saeed 78250035
*/

/*
this  file contains the implementation of the Booking class, which represents a booking made by a team for a specific pitch at a designated time slot.
 The Booking class includes attributes such as booking ID, associated team, pitch, time slot, and booking status.
  It provides methods to calculate costs, manage booking status, and compare bookings.
*/
#include "Booking.h"
#include "Team.h"
#include "Pitch.h"
#include "Enums.h"

int Booking::totalBookings = 0;

Booking::Booking()
{
    bookingId = 0;
    team = nullptr;     
    pitch = nullptr;    
    slot = TimeSlot();  
    status = BookingStatus::CONFIRMED;
    totalBookings++;
}

Booking::Booking(int id, Team* team, Pitch* pitch, TimeSlot slot)
{
    bookingId = id;
    this->team = team;   
    this->pitch = pitch; 
    this->slot = slot;   
    status = BookingStatus::CONFIRMED;
    totalBookings++;
}

// total cost of the booking = the pitch's hourly price (one hour slots only)
double Booking::calculateTotalCost() const
{
    if (pitch == nullptr)
    {
        // safety to check  if no pitch linked, nothing to charge
        return 0.0;
    }
    return pitch->getPricePerHour();
}

// cost per player = total cost split across the team's current members
double Booking::calculateCostPerPlayer() const
{
    double totalCost = calculateTotalCost();

    if (team == nullptr)
    {
        return totalCost;
    }

    int memberCount = team->getMemberCount();

    if (memberCount == 0)
    {
        return totalCost;
    }

    return totalCost / memberCount;
}


// Method that cancels booking.
void Booking::cancel()
{
    status = BookingStatus::CANCELLED;
}

// two bookings are considered equal if they are for the same pitch at the same time slot
bool Booking::operator==(const Booking& other) const
{
    if (pitch == nullptr || other.pitch == nullptr)
    {
        // if either side has no pitch linked, they cannot be the (same) booking
        return false;
    }
    return (pitch == other.pitch) && (slot == other.slot);
}

// normal operating overloading >.
bool Booking::operator>(const Booking& other) const
{
    return calculateCostPerPlayer() > other.calculateCostPerPlayer();
}

// prints a full summary line for the booking: id, team, pitch, slot, costs and status
std::ostream& operator<<(std::ostream& out, const Booking& booking)
{
    out << booking.bookingId << " | ";

    if (booking.team != nullptr)
    {
        out << booking.team->getTeamName();
    }
    else
    {
        out << "No team";
    }
    out << " | ";

    if (booking.pitch != nullptr)
    {
        out << booking.pitch->getName();
    }
    else
    {
        out<< "No pitch";
    }
    out << " | " << booking.slot.toString();

    out << " | Total: " << booking.calculateTotalCost() << " EGP";
    out << " | Per player: " << booking.calculateCostPerPlayer() << " EGP";

    out << " | ";
    if (booking.status == BookingStatus::CONFIRMED)
    {
        out << "CONFIRMED";
    }
    else
    {
        out << "CANCELLED";
    }

    return out;
}

int Booking::getTotalBookings()
{
    return totalBookings;
}

int Booking::getBookingId() const
{
    return bookingId;
}

Team* Booking::getTeam() const
{
    return team;
}

Pitch* Booking::getPitch() const
{
    return pitch;
}

TimeSlot Booking::getSlot() const
{
    return slot;
}

BookingStatus Booking::getStatus() const
{
    return status;
}