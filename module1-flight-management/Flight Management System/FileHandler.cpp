// FileHandler.cpp
// basic file handling: read from flights.txt and write to flights.txt

#include <fstream>
#include <iostream>
#include <vector>
#include "FileHandler.h"

// removes spaces / tabs / \r (windows line ending) from both ends of a string
static string trim(string s) {
    size_t a = 0;
    while (a < s.size() && (s[a] == ' ' || s[a] == '\t' || s[a] == '\r')) a++;
    size_t b = s.size();
    while (b > a && (s[b - 1] == ' ' || s[b - 1] == '\t' || s[b - 1] == '\r')) b--;
    return s.substr(a, b - a);
}

// splits a line at every comma
static vector<string> splitLine(string line) {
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

// reads flights.txt and inserts every valid line into the tree
// returns how many flights were added (-1 if file is not found)
// blank lines are ignored, bad lines are skipped with a message
int loadFromFile(BST& tree, string filename) {
    ifstream fin(filename.c_str());
    if (!fin) {
        return -1;
    }

    int added = 0;
    string line;

    while (getline(fin, line)) {
        if (trim(line).empty())
            continue;                                   // blank line

        vector<string> p = splitLine(line);
        ItemType f;

        bool ok = (p.size() == 9)
               && parseInt(p[0], f.id) && f.id > 0
               && isValidTime(p[4])
               && isValidTime(p[5])
               && parseDuration(p[6], f.duration)       // works for 1:45/1.75, 1:45 and 1.75
               && parseInt(p[7], f.price) && f.price >= 0;

        if (!ok) {
            cout << "Skipping invalid line in " << filename << ": " << trim(line) << endl;
            continue;
        }

        f.source = p[1];
        f.destination = p[2];
        f.airline = p[3];
        f.depTime = p[4];
        f.arrTime = p[5];
        f.status = p[8];

        if (tree.insert(f))
            added++;
    }

    fin.close();
    return added;
}

// writes all flights to the file (preorder, so same tree is made on loading)
void saveToFile(BST& tree, string filename) {
    ofstream fout(filename.c_str());
    tree.preorder(tree.getRoot(), fout);
    fout.close();
}
