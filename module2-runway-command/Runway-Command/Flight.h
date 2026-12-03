#ifndef FLIGHT_H
#define FLIGHT_H

#include <string>
using namespace std;

// delay can not go above this, so a flight never overtakes a higher status
const int MAX_DELAY = 99;

enum Status { SCHEDULED, DELAYED, EMERGENCY };

struct Flight {
    int id;
    string source;
    string destination;
    string airline;
    string depTime;      // HH:MM
    string arrTime;      // HH:MM
    double duration;     // hours
    int price;
    Status status;
    int delay;           // minutes
    int score;           // calculated, not typed by the user

    Flight() : id(0), duration(0.0), price(0), status(SCHEDULED), delay(0), score(0) {}
};

// Base Score + Delay Minutes (Emergency 300, Delayed 200, Scheduled 100)
int calcScore(Status status, int delay);

string statusToString(Status status);
bool parseStatus(const string& text, Status& out);     // any letter case

#endif
