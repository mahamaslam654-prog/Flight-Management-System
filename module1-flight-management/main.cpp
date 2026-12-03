// main.cpp
// Flight Management System using Binary Search Tree (BST)
// DSA Lab - Module 1

#include <iostream>
#include <string>
#include <iomanip>
#include <cstdlib>
#include "Flight.h"
#include "BST.h"
#include "FileHandler.h"
using namespace std;

// ---------- safe input helpers ----------
// every helper keeps asking until the user types something valid,
// so wrong input (letters instead of numbers etc.) can never break the program

// reads one word (no spaces). Exits cleanly if the input ends.
string readToken(string prompt) {
    string s;
    cout << prompt;
    if (!(cin >> s)) {
        cout << endl << "Input closed. Exiting." << endl;
        exit(0);
    }
    return s;
}

int readInt(string prompt, int minValue) {
    int v;
    while (true) {
        string s = readToken(prompt);
        if (parseInt(s, v) && v >= minValue)
            return v;
        cout << "  Invalid number, please enter a whole number (minimum " << minValue << ")." << endl;
    }
}

// city / airline names: one word, no commas (commas would break flights.txt)
string readName(string prompt) {
    while (true) {
        string s = readToken(prompt);
        if (s.find(',') == string::npos)
            return s;
        cout << "  Commas are not allowed. Use one word like AirBlue." << endl;
    }
}

string readTime(string prompt) {
    while (true) {
        string s = readToken(prompt);
        if (isValidTime(s))
            return s;
        cout << "  Invalid time. Use HH:MM in 24 hour format, e.g. 09:30." << endl;
    }
}

double readDuration(string prompt) {
    double d;
    while (true) {
        string s = readToken(prompt);
        if (parseDuration(s, d))
            return d;
        cout << "  Invalid duration. Use 1:45 or 1.75 (more than 0 and up to 24 hours)." << endl;
    }
}

// accepts scheduled / delayed / cancelled in any letter case
string readStatus(string prompt) {
    while (true) {
        string s = readToken(prompt);
        for (size_t i = 0; i < s.size(); i++)
            s[i] = tolower((unsigned char)s[i]);
        if (s == "scheduled") return "Scheduled";
        if (s == "delayed")   return "Delayed";
        if (s == "cancelled") return "Cancelled";
        cout << "  Status must be Scheduled, Delayed or Cancelled." << endl;
    }
}

void showMenu() {
    cout << endl;
    cout << "========== FLIGHT MANAGEMENT SYSTEM ==========" << endl;
    cout << "1. Add New Flight" << endl;
    cout << "2. Search Flight by ID" << endl;
    cout << "3. Delete Flight by ID" << endl;
    cout << "4. Display All Flights (Ascending Flight ID)" << endl;
    cout << "5. Calculate Flight Duration and ETA" << endl;
    cout << "6. Surprise Feature (Find flights by destination)" << endl;
    cout << "7. Save Flights to File" << endl;
    cout << "8. Load Flights from File" << endl;
    cout << "0. Exit" << endl;
    cout << "==============================================" << endl;
    cout << "Enter your choice: ";
}

int main() {
    BST tree;
    string file = "flights.txt";
    int choice;

    // load saved records when program starts
    int n = loadFromFile(tree, file);
    if (n == -1)
        cout << "No flights.txt found, starting with empty tree." << endl;
    else
        cout << n << " flight(s) loaded from " << file << endl;

    do {
        showMenu();

        // read the choice as text first, so letters like "abc" do not break cin
        string input;
        if (!(cin >> input)) {
            cout << endl << "Input closed. Exiting." << endl;
            break;
        }
        if (!parseInt(input, choice))
            choice = -1;                    // not a number -> handled as invalid below

        if (choice == 1) {
            ItemType f;
            f.id          = readInt("Flight ID: ", 1);
            f.source      = readName("Source: ");
            f.destination = readName("Destination: ");
            f.airline     = readName("Airline: ");
            f.depTime     = readTime("Departure (HH:MM): ");
            f.arrTime     = readTime("Arrival (HH:MM): ");
            f.duration    = readDuration("Duration (e.g. 1:45 or 1.75): ");
            f.price       = readInt("Ticket price: ", 0);
            f.status      = readStatus("Status (Scheduled/Delayed/Cancelled): ");

            if (tree.insert(f))
                cout << "Flight " << f.id << " added." << endl;
            else
                cout << "Flight ID " << f.id << " already exists! Duplicate not allowed." << endl;
        }
        else if (choice == 2) {
            int id = readInt("Enter Flight ID to search: ", 1);
            NodeType* res = tree.search(tree.getRoot(), id);
            if (res == NULL) {
                cout << "Flight " << id << " not found." << endl;
            } else {
                cout << "Flight found!" << endl;
                tree.printHeader();
                tree.printRow(res);
            }
        }
        else if (choice == 3) {
            int id = readInt("Enter Flight ID to delete: ", 1);
            if (tree.Delete(id))
                cout << "Flight " << id << " deleted." << endl;
            else
                cout << "Flight " << id << " not found, nothing deleted." << endl;
        }
        else if (choice == 4) {
            if (tree.getRoot() == NULL) {
                cout << "No flights to display." << endl;
            } else {
                tree.printHeader();
                tree.inorder(tree.getRoot());
            }
        }
        else if (choice == 5) {
            if (tree.getRoot() == NULL) {
                cout << "No flights in the tree." << endl;
            } else {
                cout << left << setw(6) << "ID" << setw(8) << "Dep" << setw(8) << "Dur"
                     << setw(8) << "ETA" << setw(8) << "Sched" << "Result" << endl;
                cout << "-------------------------------------------" << endl;
                tree.showETA(tree.getRoot());
            }
        }
        else if (choice == 6) {
            string city = readName("Enter destination city: ");
            int count = 0;
            NodeType* cheapest = NULL;
            tree.findByDestination(tree.getRoot(), city, count, cheapest);
            if (count == 0) {
                cout << "No flights going to " << city << "." << endl;
            } else {
                cout << count << " flight(s) found. Cheapest is Flight "
                     << cheapest->data.id << " (" << cheapest->data.airline
                     << ") at Rs " << cheapest->data.price << endl;
            }
        }
        else if (choice == 7) {
            saveToFile(tree, file);
            cout << "Flights saved to " << file << endl;
        }
        else if (choice == 8) {
            int added = loadFromFile(tree, file);
            if (added == -1)
                cout << "Could not open " << file << endl;
            else
                cout << added << " new flight(s) loaded (duplicates skipped)." << endl;
        }
        else if (choice == 0) {
            cout << "Goodbye!" << endl;
        }
        else {
            cout << "Invalid choice, try again." << endl;
        }

    } while (choice != 0);

    return 0;
}
