/*
Hussien Mohamed Abbas 78250084
Hamza Mohamed Radwan 78250087
Zyad Mohamed Radwan 78250109
Seif Mohamed Hassan 78250121
Adam Sameh Saeed 78250035
*/
#ifndef BOOKING_H
#define BOOKING_H
#include<iostream>
#include "TimeSlot.h"
#include "Enums.h"
class Team;
class Pitch;
class Booking
{

private:

 int bookingId;
 Team* team;//agg
 Pitch* pitch;//agg
 TimeSlot slot;//composition
 BookingStatus status; // from enum
 static int totalBookings;

public:
Booking();
Booking(int id,Team* team,Pitch* pitch,TimeSlot slot);//this pointer for team,pitch,slot
double calculateTotalCost() const;
double calculateCostPerPlayer() const;
void cancel();
bool operator==(const Booking& other) const;
bool operator>(const Booking& other) const;
friend std::ostream& operator<<(std::ostream& os,const Booking& booking);
static int getTotalBookings();
int getBookingId() const;
Team* getTeam() const;
Pitch* getPitch() const;
TimeSlot getSlot() const;
BookingStatus getStatus() const;

};
#endif
