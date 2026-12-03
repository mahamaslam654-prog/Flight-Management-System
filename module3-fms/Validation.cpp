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

static bool isSpace(char c) { return c == ' ' || c == '\t' || c == '\r' || c == '\n'; }

string trim(const string& s) {
    size_t a = 0, b = s.size();
    while (a < b && isSpace(s[a])) a++;
    while (b > a && isSpace(s[b - 1])) b--;
    return s.substr(a, b - a);
}

bool equalsIgnoreCase(const string& a, const string& b) {
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); i++)
        if (tolower((unsigned char)a[i]) != tolower((unsigned char)b[i])) return false;
    return true;
}

// accepts 101 or -5; rejects "", "abc", "12abc", "3.5" and numbers too big for int
bool parseInt(const string& s, int& out) {
    bool negative = !s.empty() && s[0] == '-';
    size_t i = negative ? 1 : 0;
    if (i >= s.size()) return false;
    int v = 0;
    for (; i < s.size(); i++) {
        if (!isdigit((unsigned char)s[i])) return false;
        int digit = s[i] - '0';
        if (v > (INT_MAX - digit) / 10) return false;
        v = v * 10 + digit;
    }
    out = negative ? -v : v;
    return true;
}

// digits with at most one dot (so nan, inf, 1e5 and signs are rejected)
bool parseDuration(const string& s, double& out) {
    int dots = 0, digits = 0;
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

// result is always HH:MM because times are compared as text
bool parseTime(const string& s, string& out) {
    size_t colon = s.find(':');
    if ((colon != 1 && colon != 2) || s.size() != colon + 3) return false;
    for (size_t i = 0; i < s.size(); i++)
        if (i != colon && !isdigit((unsigned char)s[i])) return false;
    int h = atoi(s.substr(0, colon).c_str());
    int m = atoi(s.substr(colon + 1).c_str());
    if (h > 23 || m > 59) return false;
    out = (h < 10 ? "0" : "") + intToString(h) + ":" + (m < 10 ? "0" : "") + intToString(m);
    return true;
}

bool isValidName(const string& s) {
    if (s.empty()) return false;
    for (size_t i = 0; i < s.size(); i++)
        if (s[i] == ',' || (unsigned char)s[i] < 32) return false;
    return true;
}
