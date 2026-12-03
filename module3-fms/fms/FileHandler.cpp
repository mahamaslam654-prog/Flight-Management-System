#include <fstream>
#include <iostream>
#include <iomanip>
#include "FileHandler.h"
#include "Validation.h"

const int FLIGHT_FIELDS = 11;

static vector<string> splitLine(const string& line) {
    vector<string> parts;
    size_t start = 0, comma;
    while ((comma = line.find(',', start)) != string::npos) {
        parts.push_back(trim(line.substr(start, comma - start)));
        start = comma + 1;
    }
    parts.push_back(trim(line.substr(start)));
    return parts;
}

static void skipMessage(int lineNo, const string& filename, const string& why) {
    cout << "Skipping line " << lineNo << " of " << filename << ": " << why << "." << endl;
}

int loadRoutes(Graph& graph, const string& filename, int& skipped) {
    skipped = 0;
    ifstream fin(filename.c_str());
    if (!fin) return -1;
    string line;
    int lineNo = 0, loaded = 0;
    while (getline(fin, line)) {
        lineNo++;
        if (trim(line).empty()) continue;
        vector<string> p = splitLine(line);
        int km;
        if (p.size() != 3 || !isValidName(p[0]) || !isValidName(p[1]) || !parseInt(p[2], km) || km < 1) {
            skipMessage(lineNo, filename, "expected Airport1,Airport2,distance (km, 1 or more)");
            skipped++;
            continue;
        }
        int r = graph.addRoute(p[0], p[1], km);
        if (r == 0) loaded++;
        else {
            skipMessage(lineNo, filename, r == 1 ? "route to the same airport" : "duplicate route");
            skipped++;
        }
    }
    return loaded;
}

bool backupFile(const string& filename) {
    ifstream fin(filename.c_str(), ios::binary);
    if (!fin) return false;
    ofstream fout((filename + ".bak").c_str(), ios::binary);
    if (!fout) return false;
    if (fin.peek() != EOF) fout << fin.rdbuf();
    fout.close();
    return !fout.fail();
}

bool saveRoutes(const Graph& graph, const string& filename) {
    ofstream fout(filename.c_str());
    if (!fout) return false;
    const vector<RouteRec>& r = graph.routes();
    for (size_t i = 0; i < r.size(); i++)
        fout << graph.getName(r[i].a) << "," << graph.getName(r[i].b) << "," << r[i].km << "\n";
    fout.close();
    return !fout.fail();
}

// checks one line and fills f; returns false and sets 'why' if anything is wrong
static bool parseFlightLine(const string& line, const Graph& graph, Flight& f, string& why) {
    vector<string> p = splitLine(line);
    int fileScore;
    if ((int)p.size() != FLIGHT_FIELDS) { why = "expected 11 fields separated by commas"; return false; }
    if (!parseInt(p[0], f.id) || f.id < 1) { why = "Flight ID must be a whole number of 1 or more"; return false; }
    if (!isValidName(p[1]) || !isValidName(p[2]) || !isValidName(p[3])) {
        why = "source, destination and airline must not be empty"; return false;
    }
    if (!parseTime(p[4], f.depTime) || !parseTime(p[5], f.arrTime)) {
        why = "times must be HH:MM (00:00 to 23:59)"; return false;
    }
    if (!parseDuration(p[6], f.duration)) { why = "duration must be above 0 and up to 24 hours"; return false; }
    if (!parseInt(p[7], f.price) || f.price < 0) { why = "price must be a whole number, 0 or more"; return false; }
    if (!parseStatus(p[8], f.status)) { why = "unknown status"; return false; }
    if (!parseInt(p[9], f.delay) || f.delay < 0 || f.delay > MAX_DELAY) {
        why = "delay minutes must be a whole number from 0 to 99"; return false;
    }
    if (!parseInt(p[10], fileScore)) { why = "score field is not a number"; return false; }
    if (f.status == SCHEDULED && f.delay != 0) { why = "a Scheduled flight must have 0 delay minutes"; return false; }
    if (f.status == DELAYED && f.delay < 1) { why = "a Delayed flight must have at least 1 delay minute"; return false; }

    int a = graph.indexOf(p[1]), b = graph.indexOf(p[2]);
    if (a == -1 || b == -1) { why = "source or destination is not in routes.txt"; return false; }
    if (a == b || graph.edgeKm(a, b) == -1) { why = "no direct route joins " + p[1] + " and " + p[2]; return false; }

    f.source = graph.getName(a);
    f.destination = graph.getName(b);
    f.airline = p[3];
    f.score = calcScore(f.status, f.delay);       // the score column in the file is ignored
    return true;
}

int loadFlights(BST& tree, Graph& graph, const string& filename, int& skipped) {
    skipped = 0;
    ifstream fin(filename.c_str());
    if (!fin) return -1;
    string line;
    int lineNo = 0, loaded = 0;
    while (getline(fin, line)) {
        lineNo++;
        if (trim(line).empty()) continue;
        Flight f;
        string why;
        if (!parseFlightLine(line, graph, f, why)) {
            skipMessage(lineNo, filename, why);
            skipped++;
        } else if (tree.insert(f) == NULL) {
            skipMessage(lineNo, filename, "Flight ID " + intToString(f.id) + " is already loaded");
            skipped++;
        } else
            loaded++;
    }
    return loaded;
}

bool saveFlights(const BST& tree, const string& filename) {
    ofstream fout(filename.c_str());
    if (!fout) return false;
    vector<Flight*> list;
    tree.preorder(list);                 // preorder keeps the same tree shape after reload
    fout << fixed << setprecision(2);
    for (size_t i = 0; i < list.size(); i++) {
        const Flight& f = *list[i];
        fout << f.id << "," << f.source << "," << f.destination << "," << f.airline << ","
             << f.depTime << "," << f.arrTime << "," << f.duration << "," << f.price << ","
             << statusToString(f.status) << "," << f.delay << "," << f.score << "\n";
    }
    fout.close();
    return !fout.fail();
}
