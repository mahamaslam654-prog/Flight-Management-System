// Runway Command - Flight Management System Module 2

#include <iostream>
#include <iomanip>
#include <climits>
#include <string>
#include <vector>
#include "Flight.h"
#include "MaxHeap.h"
#include "FileHandler.h"
#include "Validation.h"
using namespace std;

// thrown when the input ends (Ctrl+D / Ctrl+Z), main saves and exits
struct InputClosed {};

// input is read as whole lines so a bad line can not stay behind in cin
string readLine(const string& prompt) {
    string s;
    cout << prompt;
    if (!getline(cin, s))
        throw InputClosed();
    return trim(s);
}

int readInt(const string& prompt, int minValue = INT_MIN, int maxValue = INT_MAX) {
    while (true) {
        int v;
        if (parseInt(readLine(prompt), v) && v >= minValue && v <= maxValue)
            return v;

        if (minValue == INT_MIN && maxValue == INT_MAX)
            cout << "  Invalid number, please enter a whole number." << endl;
        else if (maxValue == INT_MAX)
            cout << "  Invalid number, please enter a whole number (minimum " << minValue << ")." << endl;
        else
            cout << "  Invalid number, please enter a whole number from " << minValue
                 << " to " << maxValue << "." << endl;
    }
}

// spaces are fine, commas are not (they would break the file)
string readName(const string& prompt) {
    while (true) {
        string s = readLine(prompt);
        if (isValidName(s))
            return s;
        cout << "  Name can not be empty or contain commas." << endl;
    }
}

string readTime(const string& prompt) {
    while (true) {
        string t;
        if (parseTime(readLine(prompt), t))
            return t;
        cout << "  Invalid time. Use HH:MM in 24 hour format, e.g. 09:30." << endl;
    }
}

double readDuration(const string& prompt) {
    while (true) {
        double d;
        if (parseDuration(readLine(prompt), d))
            return d;
        cout << "  Invalid duration. Use hours as a number like 1.75 (more than 0, up to 24)." << endl;
    }
}

Status readRegisterStatus(const string& prompt) {
    while (true) {
        Status s;
        if (!parseStatus(readLine(prompt), s))
            cout << "  Status must be Scheduled or Delayed." << endl;
        else if (s == EMERGENCY)
            cout << "  A flight can not be registered as Emergency. "
                 << "Register it as Scheduled or Delayed, then use option 4." << endl;
        else
            return s;
    }
}

void showMenu() {
    cout << endl;
    cout << "============== RUNWAY COMMAND ==============" << endl;
    cout << "1. Register Flight" << endl;
    cout << "2. View Next Flight" << endl;
    cout << "3. Clear Flight for Takeoff" << endl;
    cout << "4. Declare Emergency" << endl;
    cout << "5. Report Flight Delay" << endl;
    cout << "6. Display Departure Board" << endl;
    cout << "0. Exit" << endl;
    cout << "=============================================" << endl;
}

void printFlight(const Flight& f) {
    cout << "Flight " << f.id << " | " << f.source << " -> " << f.destination
         << " | " << f.airline << " | Dep " << f.depTime
         << " | " << statusToString(f.status) << " | Delay " << f.delay << " min"
         << " | Score " << f.score << endl;
}

void displayBoard(const MaxHeap& heap) {
    if (heap.isEmpty()) {
        cout << "No flights are waiting." << endl;
        return;
    }

    vector<Flight> order = heap.getTakeoffOrder();

    // column widths grow with the longest value
    int idW = 2, destW = 11, airW = 7;
    for (size_t i = 0; i < order.size(); i++) {
        int w = (int)intToString(order[i].id).size();
        if (w > idW)   idW = w;
        if ((int)order[i].destination.size() > destW) destW = (int)order[i].destination.size();
        if ((int)order[i].airline.size() > airW)      airW = (int)order[i].airline.size();
    }
    idW += 2;  destW += 2;  airW += 2;

    cout << left << setw(5) << "Pos" << setw(idW) << "ID" << setw(destW) << "Destination"
         << setw(airW) << "Airline" << setw(7) << "Dep" << setw(11) << "Status"
         << "Score" << endl;
    cout << string(5 + idW + destW + airW + 7 + 11 + 5, '-') << endl;

    for (size_t i = 0; i < order.size(); i++) {
        const Flight& f = order[i];
        cout << left << setw(5) << (i + 1) << setw(idW) << f.id << setw(destW) << f.destination
             << setw(airW) << f.airline << setw(7) << f.depTime << setw(11) << statusToString(f.status)
             << f.score << endl;
    }
}

void registerFlight(MaxHeap& heap) {
    Flight f;

    f.id = readInt("Flight ID: ", 1);
    if (heap.contains(f.id)) {
        cout << "Flight ID " << f.id << " already exists! Duplicate rejected." << endl;
        return;
    }

    f.source      = readName("Source: ");
    f.destination = readName("Destination: ");
    f.airline     = readName("Airline: ");
    f.depTime     = readTime("Departure (HH:MM): ");
    f.arrTime     = readTime("Arrival (HH:MM): ");
    f.duration    = readDuration("Duration in hours (e.g. 1.75): ");
    f.price       = readInt("Ticket price: ", 0);
    f.status      = readRegisterStatus("Status (Scheduled/Delayed): ");

    if (f.status == DELAYED)
        f.delay = readInt("Delay minutes (1 to 99): ", 1, MAX_DELAY);
    else
        f.delay = 0;
    f.score = calcScore(f.status, f.delay);

    int r = heap.maxHeapInsert(f);
    if (r == 0)
        cout << "Flight " << f.id << " registered. Score = " << f.score << endl;
    else
        cout << "Flight ID " << f.id << " already exists! Duplicate rejected." << endl;
}

void viewNextFlight(const MaxHeap& heap) {
    Flight f;
    if (heap.heapMaximum(f)) {
        cout << "Next flight for takeoff:" << endl;
        printFlight(f);
    } else {
        cout << "No flights are waiting." << endl;
    }
}

void clearForTakeoff(MaxHeap& heap) {
    Flight f;
    if (heap.heapExtractMax(f)) {
        cout << "Cleared for takeoff:" << endl;
        printFlight(f);
    } else {
        cout << "Queue is empty, no flight to clear." << endl;
    }
}

void declareEmergency(MaxHeap& heap) {
    int id = readInt("Enter Flight ID: ");
    int r = heap.declareEmergency(id);
    if (r == 0)
        cout << "Emergency declared for flight " << id << ". It moves up in the queue." << endl;
    else if (r == 1)
        cout << "Flight " << id << " not found." << endl;
    else
        cout << "Flight " << id << " is already an Emergency." << endl;
}

void reportDelay(MaxHeap& heap) {
    int id = readInt("Enter Flight ID: ");
    int mins = readInt("Enter delay minutes to add: ");
    int r = heap.reportDelay(id, mins);
    if (r == 0)
        cout << "Delay added to flight " << id << ". Queue updated." << endl;
    else if (r == 1)
        cout << "Flight " << id << " not found." << endl;
    else if (r == 2)
        cout << "Delay must be at least 1 minute." << endl;
    else
        cout << "Total delay cannot go above " << MAX_DELAY << " minutes." << endl;
}

// anything that is not a number is invalid (-1)
int readChoice() {
    int choice;
    if (!parseInt(readLine("Enter your choice: "), choice))
        return -1;
    return choice;
}

int main() {
    MaxHeap heap;
    const string file = "priority_flights.txt";

    int n = loadFromFile(heap, file);
    if (n == -1)
        cout << "No " << file << " found, starting with empty queue." << endl;
    else
        cout << n << " flight(s) loaded from " << file << endl;

    try {
        int choice;
        do {
            showMenu();
            choice = readChoice();

            if (choice == 1)      registerFlight(heap);
            else if (choice == 2) viewNextFlight(heap);
            else if (choice == 3) clearForTakeoff(heap);
            else if (choice == 4) declareEmergency(heap);
            else if (choice == 5) reportDelay(heap);
            else if (choice == 6) displayBoard(heap);
            else if (choice == 0) { }
            else                  cout << "Invalid choice, try again." << endl;

        } while (choice != 0);
    }
    catch (const InputClosed&) {
        cout << endl << "Input closed. Saving and exiting." << endl;
    }

    if (saveToFile(heap, file))
        cout << "Flights saved to " << file << ". Goodbye!" << endl;
    else
        cout << "ERROR: could not save to " << file << ". Your changes were not saved!" << endl;

    return 0;
}
