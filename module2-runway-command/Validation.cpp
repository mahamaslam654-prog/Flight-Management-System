#include <cctype>
#include <climits>
#include <cstdlib>
#include <sstream>
#include "Validation.h"

string intToString(int n) {
    ostringstream out;
    out << n;
    return out.str();
}

string trim(const string& s) {
    size_t a = 0;
    while (a < s.size() && (s[a] == ' ' || s[a] == '\t' || s[a] == '\r' || s[a] == '\n')) a++;
    size_t b = s.size();
    while (b > a && (s[b - 1] == ' ' || s[b - 1] == '\t' || s[b - 1] == '\r' || s[b - 1] == '\n')) b--;
    return s.substr(a, b - a);
}

bool parseInt(const string& s, int& out) {
    size_t i = 0;
    bool negative = false;

    if (s.empty()) return false;
    if (s[0] == '-') {
        negative = true;
        i = 1;
    }
    if (i >= s.size()) return false;

    int v = 0;
    for (; i < s.size(); i++) {
        if (!isdigit((unsigned char)s[i])) return false;
        int digit = s[i] - '0';
        if (v > (INT_MAX - digit) / 10) return false;   // too big for int
        v = v * 10 + digit;
    }

    out = negative ? -v : v;
    return true;
}

// digits and at most one dot, so nan / inf / 1e5 are rejected
bool parseDuration(const string& s, double& out) {
    int dots = 0, digits = 0;
    if (s.empty()) return false;
    for (size_t i = 0; i < s.size(); i++) {
        if (s[i] == '.') dots++;
        else if (isdigit((unsigned char)s[i])) digits++;
        else return false;
    }
    if (dots > 1 || digits == 0) return false;

    double d = atof(s.c_str());
    if (d <= 0.0 || d > 24.0) return false;

    out = d;
    return true;
}

// output is always HH:MM, "9:30" would sort after "10:00" as text
bool parseTime(const string& s, string& out) {
    size_t colon = s.find(':');
    if (colon != 1 && colon != 2) return false;
    if (s.size() != colon + 3) return false;

    for (size_t i = 0; i < s.size(); i++) {
        if (i == colon) continue;
        if (!isdigit((unsigned char)s[i])) return false;
    }

    int h = 0;
    for (size_t i = 0; i < colon; i++)
        h = h * 10 + (s[i] - '0');
    int m = (s[colon + 1] - '0') * 10 + (s[colon + 2] - '0');

    if (h > 23 || m > 59) return false;

    out = "";
    if (h < 10) out += "0";
    out += intToString(h);
    out += ":";
    if (m < 10) out += "0";
    out += intToString(m);
    return true;
}

bool isValidName(const string& s) {
    if (s.empty()) return false;
    for (size_t i = 0; i < s.size(); i++) {
        if (s[i] == ',') return false;
        if ((unsigned char)s[i] < 32) return false;
    }
    return true;
}
