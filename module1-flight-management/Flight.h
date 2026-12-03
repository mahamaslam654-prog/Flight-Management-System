// Flight.h
// ItemType (flight record), NodeType (BST node) and time helper functions

#ifndef FLIGHT_H
#define FLIGHT_H

#include <string>
using namespace std;

// one flight record
struct ItemType {
    int id;
    string source;
    string destination;
    string airline;
    string depTime;      // "09:30"
    string arrTime;      // scheduled arrival "11:15"
    double duration;     // in hours, e.g. 1.75
    int price;
    string status;       // Scheduled / Delayed / Cancelled
};

// one node of the tree
struct NodeType {
    ItemType data;
    NodeType* left;
    NodeType* right;
    NodeType* parent;
};

// time helpers (defined in Flight.cpp)
int toMinutes(string t);            // "09:30" -> 570
string toTime(int mins);            // 570 -> "09:30"
string durationToText(double d);    // 1.75 -> "1:45"

// input checking helpers (defined in Flight.cpp)
bool parseInt(string s, int& out);              // true only if the whole text is a valid integer
bool isValidTime(string t);                     // true for "HH:MM" (00:00 to 23:59)
bool parseDuration(string s, double& out);      // accepts "1:45", "1.75" or "1:45/1.75"

#endif
