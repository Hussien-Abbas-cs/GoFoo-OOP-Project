/*
Hussien Mohamed Abbas 78250084
Hamza Mohamed Radwan 78250087
Zyad Mohamed Radwan 78250109
Seif Mohamed Hassan 78250121
Adam Sameh Saeed 78250035
*/
/*
this file contains the implementation of the Pitch class,which represents a football pitch in the GoFoo system.
The Pitch class includes attributes such as pitch ID, name, area, size, and price per hour.
It provides methods to display pitch information and retrieve specific attributes
*/

#include "Pitch.h"
#include <iomanip>
#include "Enums.h"

Pitch::Pitch()
{
    pitchId = 0;
    pitchName = "";
    pitchArea = "";
    pitchSize = PitchSize::FIVE;
    pricePerHour = 0.0;
}

Pitch::Pitch(int id, std::string name, std::string area, PitchSize size, double price)
{
    pitchId = id;
    pitchName = name;
    pitchArea = area;
    pitchSize = size;
    pricePerHour = price;
}

// prints one line describing the pitch.
void Pitch::displayPitch() const
{
    std::cout << pitchId << " | " << pitchName << " | " << pitchArea << " | ";
    std::cout << pitchSizeToString(pitchSize);
    std::cout << " | " << std::fixed << std::setprecision(2) << pricePerHour << " EGP/hour." << std::endl;
}

std::string Pitch::getName() const
{
    return pitchName;
}

double Pitch::getPricePerHour() const
{
    return pricePerHour;
}
int Pitch::getPitchId()const
{
    return pitchId;
}