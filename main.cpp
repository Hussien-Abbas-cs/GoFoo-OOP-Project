/*
Hussien Mohamed Abbas 78250084
Hamza Mohamed Radwan 78250087
Zyad Mohamed Radwan 78250109
Seif Mohamed Hassan 78250121
Adam Sameh Saeed 78250035
*/

// This is the running file of the GoFoo system: it only contains int main(),
// which shows the console menu and calls the GoFooSystem controller.

#include <iostream>
#include <string>
#include "Enums.h"
#include "User.h"
#include "Player.h"
#include "Captain.h"
#include "TimeSlot.h"
#include "Pitch.h"
#include "Team.h"
#include "Booking.h"
#include "GoFooSystem.h"

using namespace std;

int main()
{
    GoFooSystem goFoo;
    int choice = 0;

    do
    {
        cout << "\n===== GoFoo - Football Hour Booking =====\n";
        cout << " 1. Register Player\n";
        cout << " 2. Create a Team\n";
        cout << " 3. Join a Team\n";
        cout << " 4. Leave a Team\n";
        cout << " 5. Book a Football Hour\n";
        cout << " 6. Cancel a Booking\n";
        cout << " 7. View Pitches\n";
        cout << " 8. View All Teams\n";
        cout << " 9. View Bookings\n";
        cout << "10. View All Players\n";
        cout << "11. Exit\n";
        cout << "=========================================\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice))
        {
            if (cin.eof()) // input closed: leave instead of looping forever
                break;
            cin.clear();
            cin.ignore(10000, '\n');
            choice = 0;
            cout << "Invalid input: please enter a number from 1 to 11." << endl;
            continue;
        }
        cin.ignore(10000, '\n');
        cout << endl;

        switch (choice)
        {
        case 1: // Register Player
        {
            string name, area;
            int posChoice, typeChoice;

            cout << "Name: ";
            getline(cin, name);
            if (name.empty())
            {
                cout << "Invalid input: name cannot be empty." << endl;
                break;
            }

            cout << "Area: ";
            getline(cin, area);
            if (area.empty())
            {
                cout << "Invalid input: area cannot be empty." << endl;
                break;
            }

            cout << "Position (1=Goalkeeper, 2=Defender, 3=Midfielder, 4=Forward): ";
            if (!(cin >> posChoice))
            {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Invalid input: please enter a number." << endl;
                break;
            }
            cin.ignore(10000, '\n');
            if (posChoice < 1 || posChoice > 4)
            {
                cout << "Invalid position. Choose a number from 1 to 4." << endl;
                break;
            }

            cout << "Type (1=Player, 2=Captain): ";
            if (!(cin >> typeChoice))
            {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Invalid input: please enter a number." << endl;
                break;
            }
            cin.ignore(10000, '\n');
            if (typeChoice != 1 && typeChoice != 2)
            {
                cout << "Invalid type. Choose 1 for Player or 2 for Captain." << endl;
                break;
            }

            bool isCaptain = (typeChoice == 2);
            Player *p = goFoo.registerPlayer(name, area, stringToPosition(to_string(posChoice)), isCaptain);
            if (p != nullptr)
            {
                cout << (isCaptain ? "Captain" : "Player")
                     << " registered successfully. ID: " << p->getUserId() << endl;
            }
            break;
        }

        case 2: // Create a Team
        {
            int captainId, maxSize;
            string teamName;

            cout << "Captain ID: ";
            if (!(cin >> captainId))
            {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Invalid input: please enter a number." << endl;
                break;
            }
            cin.ignore(10000, '\n');

            cout << "Team name: ";
            getline(cin, teamName);
            if (teamName.empty())
            {
                cout << "Invalid input: team name cannot be empty." << endl;
                break;
            }

            cout << "Max team size (5-11): ";
            if (!(cin >> maxSize))
            {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Invalid input: please enter a number." << endl;
                break;
            }
            cin.ignore(10000, '\n');

            Team *t = goFoo.createTeam(captainId, teamName, maxSize);
            if (t != nullptr)
                cout << "Team created successfully. Team ID: " << t->getTeamId() << endl;
            break;
        }

        case 3: // Join a Team
        {
            int playerId, teamId;

            cout << "Player ID: ";
            if (!(cin >> playerId))
            {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Invalid input: please enter a number." << endl;
                break;
            }
            cin.ignore(10000, '\n');

            cout << "Team ID: ";
            if (!(cin >> teamId))
            {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Invalid input: please enter a number." << endl;
                break;
            }
            cin.ignore(10000, '\n');

            if (goFoo.joinTeam(playerId, teamId))
                cout << "Player joined the team successfully." << endl;
            break;
        }

        case 4: // Leave a Team
        {
            int playerId;

            cout << "Player ID: ";
            if (!(cin >> playerId))
            {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Invalid input: please enter a number." << endl;
                break;
            }
            cin.ignore(10000, '\n');

            if (goFoo.leaveTeam(playerId))
                cout << "Player left the team successfully." << endl;
            break;
        }

        case 5: // Book a Football Hour
        {
            int captainId, pitchId, dayChoice, hour;

            cout << "Captain ID: ";
            if (!(cin >> captainId))
            {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Invalid input: please enter a number." << endl;
                break;
            }
            cin.ignore(10000, '\n');

            cout << "Pitch ID: ";
            if (!(cin >> pitchId))
            {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Invalid input: please enter a number." << endl;
                break;
            }
            cin.ignore(10000, '\n');

            cout << "Day (1=Saturday, 2=Sunday, 3=Monday, 4=Tuesday, 5=Wednesday, 6=Thursday, 7=Friday): ";
            if (!(cin >> dayChoice))
            {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Invalid input: please enter a number." << endl;
                break;
            }
            cin.ignore(10000, '\n');
            if (dayChoice < 1 || dayChoice > 7)
            {
                cout << "Invalid day. Choose a number from 1 to 7." << endl;
                break;
            }

            cout << "Hour (8-23): ";
            if (!(cin >> hour))
            {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Invalid input: please enter a number." << endl;
                break;
            }
            cin.ignore(10000, '\n');

            TimeSlot slot(stringToWeekday(to_string(dayChoice)), hour);

            // bookHour checks R4, R6, R7, R8 and prints the booking on success
            Booking *b = goFoo.bookHour(captainId, pitchId, slot);
            if (b != nullptr)
                cout << "Booking confirmed. Booking ID: " << b->getBookingId() << endl;
            break;
        }

        case 6: // Cancel a Booking
        {
            int captainId, bookingId;

            cout << "Captain ID: ";
            if (!(cin >> captainId))
            {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Invalid input: please enter a number." << endl;
                break;
            }
            cin.ignore(10000, '\n');

            cout << "Booking ID: ";
            if (!(cin >> bookingId))
            {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Invalid input: please enter a number." << endl;
                break;
            }
            cin.ignore(10000, '\n');

            if (goFoo.cancelBooking(captainId, bookingId))
                cout << "Booking cancelled successfully." << endl;
            break;
        }

        case 7:
            goFoo.viewPitches();
            break;

        case 8:
            goFoo.viewAllTeams();
            break;

        case 9:
            goFoo.viewBookings();
            break;

        case 10: // View All Players, through const User* pointers (polymorphism)
            if (User::getTotalUsers == 0)
            {
                cout << "No players registered yet." << endl;
                break;
            }
            for (int id = 1; id <= User::getTotalUsers(); id++)
            {
                const User *user = goFoo.findPlayer(id);
                goFoo.displayAllUsers(user);
            }
            break;

        case 11:
            cout << "Goodbye!" << endl;
            break;

        default:
            cout << "Invalid option. Choose a number from 1 to 11." << endl;
            break;
        }

    } while (choice != 11);

    return 0; // ~GoFooSystem frees every object and array
}