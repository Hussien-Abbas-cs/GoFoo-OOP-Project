/*
Hussien Mohamed Abbas 78250084
Hamza Mohamed Radwan 78250087
Zyad Mohamed Radwan 78250109
Seif Mohamed Hassan 78250121
Adam Sameh Saeed 78250035
*/
#ifndef ENUMS_H
#define ENUMS_H

#include <string>

// Core GoFoo enumeration classes for pitches, players, schedules, and bookings
enum class PitchSize { FIVE, SEVEN, ELEVEN };                                           // Supported pitch formats (5v5, 7v7, 11v11)
enum class PlayerPosition { GOALKEEPER, DEFENDER, MIDFIELDER, FORWARD };                // Football playing positions
enum class Weekday { SATURDAY, SUNDAY, MONDAY, TUESDAY, WEDNESDAY, THURSDAY, FRIDAY };  // Days of the week for pitch scheduling
enum class BookingStatus { CONFIRMED, CANCELLED };                                      // states of a pitch booking

// converts a pitchsize enum value into readable string representation
inline std::string pitchSizeToString(PitchSize size) {
    switch (size) {
        case PitchSize::FIVE:   return "5-a-side";
        case PitchSize::SEVEN:  return "7-a-side";
        case PitchSize::ELEVEN: return "11-a-side";
        default:                return "Invalid";
    }
}

// converts  playerposition enum value into its readable string representation
inline std::string positionToString(PlayerPosition position) {
    switch (position) {
        case PlayerPosition::GOALKEEPER: return "Goalkeeper";
        case PlayerPosition::DEFENDER:   return "Defender";
        case PlayerPosition::MIDFIELDER: return "Midfielder";
        case PlayerPosition::FORWARD:    return "Forward";
        default:                         return "Invalid";
    }
}

// converts Weekday enum value into its readable string representation
inline std::string weekdayToString(Weekday day) {
    switch (day) {
        case Weekday::SATURDAY:  return "Saturday";
        case Weekday::SUNDAY:    return "Sunday";
        case Weekday::MONDAY:    return "Monday";
        case Weekday::TUESDAY:   return "Tuesday";
        case Weekday::WEDNESDAY: return "Wednesday";
        case Weekday::THURSDAY:  return "Thursday";
        case Weekday::FRIDAY:    return "Friday";
        default:                 return "Invalid";
    }
}

// converts bookingstatus enum value into its human-readable string representation
inline std::string bookingStatusToString(BookingStatus status) {
    switch (status) {
        case BookingStatus::CONFIRMED: return "Confirmed";
        case BookingStatus::CANCELLED: return "Cancelled";
        default:                       return "Invalid";
    }
}

// Converts a numeric input ("5", "7", "11") or exact label into its corresponding PitchSize enum value
inline PitchSize stringToPitchSize(const std::string& input) {
    if (input == "5"  || input == "5-a-side")  return PitchSize::FIVE;
    if (input == "7"  || input == "7-a-side")  return PitchSize::SEVEN;
    if (input == "11" || input == "11-a-side") return PitchSize::ELEVEN;
    return PitchSize::FIVE; // Default if none chosen
}

// Converts a numeric input ("1"-"4") or exact label into its corresponding PlayerPosition enum value
inline PlayerPosition stringToPosition(const std::string& input) {
    if (input == "1" || input == "Goalkeeper") return PlayerPosition::GOALKEEPER;
    if (input == "2" || input == "Defender")   return PlayerPosition::DEFENDER;
    if (input == "3" || input == "Midfielder") return PlayerPosition::MIDFIELDER;
    if (input == "4" || input == "Forward")    return PlayerPosition::FORWARD;
    return PlayerPosition::GOALKEEPER; // Default if none chosen
}

// Converts a numeric input ("1"-"7") or exact day name into its corresponding Weekday enum value
inline Weekday stringToWeekday(const std::string& input) {
    if (input == "1" || input == "Saturday")  return Weekday::SATURDAY;
    if (input == "2" || input == "Sunday")    return Weekday::SUNDAY;
    if (input == "3" || input == "Monday")    return Weekday::MONDAY;
    if (input == "4" || input == "Tuesday")   return Weekday::TUESDAY;
    if (input == "5" || input == "Wednesday") return Weekday::WEDNESDAY;
    if (input == "6" || input == "Thursday")  return Weekday::THURSDAY;
    if (input == "7" || input == "Friday")    return Weekday::FRIDAY;
    return Weekday::SATURDAY; // Default if none chosen
}

// Converts a numeric input ("1" or "2") or exact label into its corresponding BookingStatus enum value
inline BookingStatus stringToBookingStatus(const std::string& input) {
    if (input == "1" || input == "Confirmed") return BookingStatus::CONFIRMED;
    if (input == "2" || input == "Cancelled") return BookingStatus::CANCELLED;
    return BookingStatus::CONFIRMED; // Default if none chosen
}

#endif // ENUMS_H
