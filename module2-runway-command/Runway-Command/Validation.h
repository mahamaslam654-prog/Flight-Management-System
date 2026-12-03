#ifndef VALIDATION_H
#define VALIDATION_H

#include <string>
using namespace std;

string intToString(int n);
string trim(const string& s);

bool parseInt(const string& s, int& out);           // whole text must be a number
bool parseDuration(const string& s, double& out);   // hours, more than 0 and up to 24
bool parseTime(const string& s, string& out);       // "9:30" or "09:30" -> "09:30"
bool isValidName(const string& s);                  // not empty, no commas

#endif
