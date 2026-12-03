// Flight.cpp
#include <cstdlib>
#include <cctype>
#include "Flight.h"

int toMinutes(string t) {
    int h = stoi(t.substr(0, 2));
    int m = stoi(t.substr(3, 2));
    return h * 60 + m;
}

string toTime(int mins) {
    mins = mins % (24 * 60);          // if it goes past midnight
    int h = mins / 60;
    int m = mins % 60;
    string s = "";
    if (h < 10) s += "0";
    s += to_string(h) + ":";
    if (m < 10) s += "0";
    s += to_string(m);
    return s;
}

string durationToText(double d) {
    int total = (int)(d * 60 + 0.5);
    int h = total / 60;
    int m = total % 60;
    string s = to_string(h) + ":";
    if (m < 10) s += "0";
    s += to_string(m);
    return s;
}

// ---------- input checking ----------

// true only if the whole string is a number like 101 or -5 (no letters, no spaces)
bool parseInt(string s, int& out) {
    if (s.empty()) return false;
    const char* start = s.c_str();
    char* end;
    long v = strtol(start, &end, 10);
    if (*end != '\0') return false;            // something left over, e.g. "12abc"
    if (v > 2000000000L || v < -2000000000L) return false;
    out = (int)v;
    return true;
}

// true for HH:MM, e.g. 09:30 (hours 00-23, minutes 00-59)
bool isValidTime(string t) {
    if (t.size() != 5 || t[2] != ':') return false;
    for (int i = 0; i < 5; i++) {
        if (i == 2) continue;
        if (!isdigit((unsigned char)t[i])) return false;
    }
    int h = stoi(t.substr(0, 2));
    int m = stoi(t.substr(3, 2));
    return h < 24 && m < 60;
}

// accepts  1:45   or   1.75   or   1:45/1.75  (the format used in flights.txt)
// result is stored in hours, e.g. 1.75
bool parseDuration(string s, double& out) {
    size_t slash = s.find('/');
    if (slash != string::npos) {
        // "1:45/1.75" -> try the decimal part first, then the h:mm part
        if (parseDuration(s.substr(slash + 1), out))
            return true;
        s = s.substr(0, slash);
    }

    size_t colon = s.find(':');
    if (colon != string::npos) {
        int h, m;
        if (!parseInt(s.substr(0, colon), h) || !parseInt(s.substr(colon + 1), m))
            return false;
        if (h < 0 || m < 0 || m >= 60)
            return false;
        out = h + m / 60.0;
    }
    else {
        if (s.empty()) return false;
        const char* start = s.c_str();
        char* end;
        double d = strtod(start, &end);
        if (*end != '\0') return false;
        out = d;
    }
    return out > 0 && out <= 24;               // a flight must be longer than 0 and at most 24 hours
}
