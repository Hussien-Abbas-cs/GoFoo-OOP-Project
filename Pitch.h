/*
Hussien Mohamed Abbas 78250084
Hamza Mohamed Radwan 78250087
Zyad Mohamed Radwan 78250109
Seif Mohamed Hassan 78250121
Adam Sameh Saeed 78250035
*/
#ifndef PITCH_H
#define PITCH_H
#include <iostream>
#include <string>
#include "Enums.h"
class Pitch
{
private:
    int pitchId;
    std::string pitchName;
    std::string pitchArea;
    PitchSize pitchSize; // from enum
    double pricePerHour;

public:
    Pitch();
    Pitch(int id, std::string name, std::string area, PitchSize size, double price);
    void displayPitch() const;
    std::string getName() const;
    double getPricePerHour() const;
    int getPitchId()const;
};
#endif
