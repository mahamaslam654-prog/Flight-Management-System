#include <cctype>
#include "Flight.h"

int calcScore(Status status, int delay) {
    int base = 100;
    switch (status) {
        case EMERGENCY: base = 300; break;
        case DELAYED:   base = 200; break;
        case SCHEDULED: base = 100; break;
    }
    return base + delay;
}

string statusToString(Status status) {
    switch (status) {
        case EMERGENCY: return "Emergency";
        case DELAYED:   return "Delayed";
        case SCHEDULED: return "Scheduled";
    }
    return "Scheduled";
}

bool parseStatus(const string& text, Status& out) {
    string s = text;
    for (size_t i = 0; i < s.size(); i++)
        s[i] = (char)tolower((unsigned char)s[i]);

    if (s == "scheduled") { out = SCHEDULED; return true; }
    if (s == "delayed")   { out = DELAYED;   return true; }
    if (s == "emergency") { out = EMERGENCY; return true; }
    return false;
}
