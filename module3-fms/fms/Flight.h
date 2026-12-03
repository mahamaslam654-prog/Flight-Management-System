#ifndef FLIGHT_H
#define FLIGHT_H

#include <string>
using namespace std;

const int MAX_DELAY = 99;

// Scheduled / Delayed / Emergency = waiting (in BST and queue); the rest are in the BST only
enum Status { SCHEDULED, DELAYED, EMERGENCY, DEPARTED, LANDED, CANCELLED };

struct Flight {
    int id;
    string source;
    string destination;
    string airline;
    string depTime;      // always "HH:MM"
    string arrTime;
    double duration;     // hours
    int price;
    Status status;
    int delay;           // 0 to MAX_DELAY
    int score;           // calculated, never typed

    Flight() : id(0), duration(0.0), price(0), status(SCHEDULED), delay(0), score(0) {}
};

bool isWaiting(Status s);
int calcScore(Status status, int delay);
string statusToString(Status status);
bool parseStatus(const string& text, Status& out);

#endif
