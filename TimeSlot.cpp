/*
Hussien Mohamed Abbas 78250084
Hamza Mohamed Radwan 78250087
Zyad Mohamed Radwan 78250109
Seif Mohamed Hassan 78250121
Adam Sameh Saeed 78250035
*/
/*
this file contains the implementation of the TimeSlot class, which represents a specific time slot for booking a football pitch in the GoFoo system.
 The TimeSlot class includes attributes such as the day of the week and the hour of the day.
  It provides methods to validate time slots, compare them, and convert them to string representations.
*/

#include "TimeSlot.h"
#include "Enums.h"

TimeSlot::TimeSlot() : day(Weekday::SATURDAY), hour(8) {}

TimeSlot::TimeSlot(Weekday day, int hour) : day(day), hour(hour) {}

Weekday TimeSlot::getDay() const { return day; }

int TimeSlot::getHour() const { return hour; }

void TimeSlot::setDay(Weekday day) { this->day = day; }

void TimeSlot::setHour(int hour) { this->hour = hour; }
// This Function cheking the Validation of TimeSlot
bool TimeSlot::isValid() const {
    bool validDay = false;
    switch (day) {
        case Weekday::SATURDAY:
        case Weekday::SUNDAY:
        case Weekday::MONDAY:
        case Weekday::TUESDAY:
        case Weekday::WEDNESDAY:
        case Weekday::THURSDAY:
        case Weekday::FRIDAY:
            validDay = true;
            break;
        default:
            validDay = false;
            break;
    }
    return validDay && hour >= 8 && hour <= 23;
}

// Two slots are equal when they have the same day and the same hour.
bool TimeSlot::operator==(const TimeSlot& other) const {
    return day == other.day && hour == other.hour;
}
// This is method convert TimeSlot to string
std::string TimeSlot::toString() const {
    std::string hourText = std::to_string(hour);
    if (hour >= 0 && hour < 1) {
        hourText = "0" + hourText;
    }
    return weekdayToString(day) + " " + hourText + ":00";
}