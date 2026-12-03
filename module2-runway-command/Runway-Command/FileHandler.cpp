#include <fstream>
#include <iostream>
#include <iomanip>
#include <set>
#include <vector>
#include "FileHandler.h"
#include "Validation.h"

const int FIELDS_PER_LINE = 11;

static vector<string> splitLine(const string& line) {
    vector<string> parts;
    size_t start = 0;
    while (true) {
        size_t comma = line.find(',', start);
        if (comma == string::npos) {
            parts.push_back(trim(line.substr(start)));
            break;
        }
        parts.push_back(trim(line.substr(start, comma - start)));
        start = comma + 1;
    }
    return parts;
}

static bool parseFlightLine(const string& line, Flight& f, string& why) {
    vector<string> p = splitLine(line);
    int fileScore;

    if ((int)p.size() != FIELDS_PER_LINE) {
        why = "expected 11 fields separated by commas";
        return false;
    }
    if (!parseInt(p[0], f.id) || f.id < 1) {
        why = "Flight ID must be a whole number of 1 or more";
        return false;
    }
    if (!isValidName(p[1]) || !isValidName(p[2]) || !isValidName(p[3])) {
        why = "source, destination and airline must not be empty";
        return false;
    }
    if (!parseTime(p[4], f.depTime) || !parseTime(p[5], f.arrTime)) {
        why = "times must be HH:MM (00:00 to 23:59)";
        return false;
    }
    if (!parseDuration(p[6], f.duration)) {
        why = "duration must be a number of hours above 0 and up to 24";
        return false;
    }
    if (!parseInt(p[7], f.price) || f.price < 0) {
        why = "price must be a whole number, 0 or more";
        return false;
    }
    if (!parseStatus(p[8], f.status)) {
        why = "status must be Scheduled, Delayed or Emergency";
        return false;
    }
    if (!parseInt(p[9], f.delay) || f.delay < 0 || f.delay > MAX_DELAY) {
        why = "delay minutes must be a whole number from 0 to 99";
        return false;
    }
    if (!parseInt(p[10], fileScore)) {
        why = "score field is not a number";
        return false;
    }

    if (f.status == SCHEDULED && f.delay != 0) {
        why = "a Scheduled flight must have 0 delay minutes";
        return false;
    }
    if (f.status == DELAYED && f.delay < 1) {
        why = "a Delayed flight must have at least 1 delay minute";
        return false;
    }

    f.source = p[1];
    f.destination = p[2];
    f.airline = p[3];
    f.score = calcScore(f.status, f.delay);   // score in the file is ignored
    return true;
}

// returns how many flights were loaded, -1 if the file is not found
int loadFromFile(MaxHeap& heap, const string& filename) {
    ifstream fin(filename.c_str());
    if (!fin) {
        return -1;
    }

    vector<Flight> list;
    set<int> seenIds;
    string line;
    int lineNo = 0;

    while (getline(fin, line)) {
        lineNo++;
        if (trim(line).empty())
            continue;

        Flight f;
        string why;
        if (!parseFlightLine(line, f, why)) {
            cout << "Skipping line " << lineNo << " of " << filename << ": " << why << "." << endl;
            continue;
        }
        if (seenIds.count(f.id) > 0) {
            cout << "Skipping line " << lineNo << " of " << filename
                 << ": Flight ID " << f.id << " is already loaded." << endl;
            continue;
        }

        seenIds.insert(f.id);
        list.push_back(f);
    }
    fin.close();

    if (!list.empty())
        heap.buildMaxHeap(&list[0], (int)list.size());
    return (int)list.size();
}

bool saveToFile(const MaxHeap& heap, const string& filename) {
    ofstream fout(filename.c_str());
    if (!fout)
        return false;

    fout << fixed << setprecision(2);
    for (int i = 1; i <= heap.getSize(); i++) {
        const Flight& f = heap.getAt(i);
        fout << f.id << "," << f.source << "," << f.destination << ","
             << f.airline << "," << f.depTime << "," << f.arrTime << ","
             << f.duration << "," << f.price << ","
             << statusToString(f.status) << "," << f.delay << ","
             << f.score << "\n";
    }

    fout.close();
    return !fout.fail();
}
