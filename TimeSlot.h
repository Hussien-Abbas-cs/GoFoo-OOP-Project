/*
Hussien Mohamed Abbas 78250084
Hamza Mohamed Radwan 78250087
Zyad Mohamed Radwan 78250109
Seif Mohamed Hassan 78250121
Adam Sameh Saeed 78250035
*/
#ifndef TIMESLOT_H
#define TIMESLOT_H

#include <string>
#include "Enums.h"
class TimeSlot {
private:
    Weekday day;// from Enum
    int hour;
public:
    // Constructors
    TimeSlot();
    TimeSlot(Weekday day,int hour);
    // Getters
    Weekday getDay() const ;
    int getHour() const ;
    // Setters
    void setDay(Weekday day);
    void setHour(int hour);
    // Other functions
    bool isValid () const ;
    bool operator==(const TimeSlot&other) const;
    std::string toString() const;
};
#endif