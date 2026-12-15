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
    Weekday day;
    int hour;
public:
    
    TimeSlot();
    TimeSlot(Weekday day,int hour);
    
    Weekday getDay() const ;
    int getHour() const ;
   
    void setDay(Weekday day);
    void setHour(int hour);
   
    bool isValid () const ;
    bool operator==(const TimeSlot&other) const;
    std::string toString() const;
};
#endif