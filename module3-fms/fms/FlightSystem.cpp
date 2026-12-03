#include <algorithm>
#include <iostream>
#include <iomanip>
#include <sstream>
#include <climits>
#include "FlightSystem.h"
#include "FileHandler.h"
#include "Validation.h"

// thrown when the input ends (Ctrl+D); run() then saves and exits cleanly
struct InputClosed {};

// ---------- input helpers: ask again until the answer is valid ----------
static string readLine(const string& prompt) {
    string s;
    cout << prompt;
    if (!getline(cin, s)) throw InputClosed();
    return trim(s);
}

static int readInt(const string& prompt, int minValue = INT_MIN, int maxValue = INT_MAX) {
    while (true) {
        int v;
        if (parseInt(readLine(prompt), v) && v >= minValue && v <= maxValue) return v;
        cout << "  Invalid number, please enter a whole number";
        if (maxValue != INT_MAX)      cout << " from " << minValue << " to " << maxValue;
        else if (minValue != INT_MIN) cout << " (minimum " << minValue << ")";
        cout << "." << endl;
    }
}

static string readName(const string& prompt) {
    while (true) {
        string s = readLine(prompt);
        if (isValidName(s)) return s;
        cout << "  Name can not be empty or contain commas." << endl;
    }
}

static string readTime(const string& prompt) {
    while (true) {
        string t;
        if (parseTime(readLine(prompt), t)) return t;
        cout << "  Invalid time. Use HH:MM in 24 hour format, e.g. 09:30." << endl;
    }
}

static double readDuration(const string& prompt) {
    while (true) {
        double d;
        if (parseDuration(readLine(prompt), d)) return d;
        cout << "  Invalid duration. Use hours like 1.75 (more than 0, up to 24)." << endl;
    }
}

static Status readNewStatus(const string& prompt) {
    while (true) {
        Status s;
        if (parseStatus(readLine(prompt), s) && (s == SCHEDULED || s == DELAYED)) return s;
        cout << "  Status must be Scheduled or Delayed (use option 9 for an emergency)." << endl;
    }
}

// ---------- printing helpers ----------
static string durText(double d) {
    ostringstream o;
    o << fixed << setprecision(2) << d;
    return o.str();
}

static void printFlight(const Flight& f) {
    cout << "Flight " << f.id << " | " << f.source << " -> " << f.destination
         << " | " << f.airline << " | Dep " << f.depTime << " | Arr " << f.arrTime
         << " | " << statusToString(f.status) << " | Delay " << f.delay << " min"
         << " | Score " << f.score << endl;
}

// column width = longest text in that column (at least w) + 2
static size_t colWidth(const vector<Flight*>& v, string Flight::*field, size_t w) {
    for (size_t i = 0; i < v.size(); i++)
        if ((v[i]->*field).size() > w) w = (v[i]->*field).size();
    return w + 2;
}

static void printFlightTable(const vector<Flight*>& v) {
    size_t wFrom = colWidth(v, &Flight::source, 4);
    size_t wTo = colWidth(v, &Flight::destination, 2);
    size_t wAir = colWidth(v, &Flight::airline, 7);
    cout << left << setw(6) << "ID" << setw(wFrom) << "From" << setw(wTo) << "To"
         << setw(wAir) << "Airline" << setw(7) << "Dep" << setw(7) << "Arr"
         << setw(7) << "Dur" << setw(8) << "Price" << setw(11) << "Status"
         << setw(7) << "Delay" << "Score" << endl;
    cout << string(6 + wFrom + wTo + wAir + 7 + 7 + 7 + 8 + 11 + 7 + 5, '-') << endl;
    for (size_t i = 0; i < v.size(); i++) {
        const Flight& f = *v[i];
        cout << left << setw(6) << f.id << setw(wFrom) << f.source << setw(wTo) << f.destination
             << setw(wAir) << f.airline << setw(7) << f.depTime << setw(7) << f.arrTime
             << setw(7) << durText(f.duration) << setw(8) << f.price
             << setw(11) << statusToString(f.status) << setw(7) << f.delay << f.score << endl;
    }
}

// ---------- setup ----------
FlightSystem::FlightSystem(const string& flightsFile, const string& routesFile)
    : flightFile(flightsFile), routeFile(routesFile) {}

// routes first (flights need them), then flights, then the queue is rebuilt from the waiting ones
void FlightSystem::load() {
    int skippedRoutes = 0, skippedFlights = 0;
    if (loadRoutes(graph, routeFile, skippedRoutes) == -1)
        cout << "No " << routeFile << " found, starting with an empty network." << endl;
    if (loadFlights(tree, graph, flightFile, skippedFlights) == -1)
        cout << "No " << flightFile << " found, starting with no flights." << endl;
    protectSkippedLines(routeFile, skippedRoutes);
    protectSkippedLines(flightFile, skippedFlights);

    vector<Flight*> all, waiting;
    tree.inorder(all);
    for (size_t i = 0; i < all.size(); i++)
        if (isWaiting(all[i]->status)) waiting.push_back(all[i]);
    queue.buildMaxHeap(waiting);

    cout << graph.airportCount() << " airports, " << tree.size() << " flights, "
         << queue.getSize() << " waiting." << endl;
}

// skipped lines are not written back on save, so the original file is copied to .bak first
void FlightSystem::protectSkippedLines(const string& filename, int skipped) const {
    if (skipped == 0) return;
    if (backupFile(filename))
        cout << skipped << " line(s) of " << filename << " were skipped. They will not be saved again, "
             << "so the original file was copied to " << filename << ".bak." << endl;
    else
        cout << "WARNING: " << skipped << " line(s) of " << filename << " were skipped and the backup "
             << filename << ".bak could not be written. Copy the file yourself before saving!" << endl;
}

bool FlightSystem::save() {
    bool ok = true;
    if (!saveFlights(tree, flightFile)) {
        cout << "ERROR: could not save to " << flightFile << ". Flight changes were not saved!" << endl;
        ok = false;
    }
    if (!saveRoutes(graph, routeFile)) {
        cout << "ERROR: could not save to " << routeFile << ". Route changes were not saved!" << endl;
        ok = false;
    }
    if (ok) cout << "Saved to " << flightFile << " and " << routeFile << ". Goodbye!" << endl;
    return ok;
}

void FlightSystem::showMenu() const {
    cout << endl;
    cout << "=================== FLIGHT MANAGEMENT SYSTEM ===================" << endl;
    cout << "FLIGHT RECORDS (BST)            RUNWAY (PRIORITY QUEUE)" << endl;
    cout << " 1. Add Flight                   7. Departure Board" << endl;
    cout << " 2. Search Flight                8. Clear Next for Takeoff" << endl;
    cout << " 3. Cancel Flight                9. Declare Emergency" << endl;
    cout << " 4. Display All Flights         10. Report Delay" << endl;
    cout << " 5. Flights in ID Range" << endl;
    cout << " 6. Count per Destination" << endl;
    cout << "AIRPORT NETWORK (GRAPH)" << endl;
    cout << "11. Add Route                   12. Display Network" << endl;
    cout << "13. Reachable Airports (BFS)    14. Fewest-Stops Route (BFS)" << endl;
    cout << "15. All Possible Routes (DFS)" << endl;
    cout << " 0. Save and Exit" << endl;
    cout << "================================================================" << endl;
}

void FlightSystem::run() {
    load();
    try {
        int choice;
        do {
            showMenu();
            int v;
            choice = parseInt(readLine("Enter your choice: "), v) ? v : -1;
            switch (choice) {
                case 1:  addFlight(); break;
                case 2:  searchFlight(); break;
                case 3:  cancelFlight(); break;
                case 4:  displayAll(); break;
                case 5:  flightsInRange(); break;
                case 6:  countPerDestination(); break;
                case 7:  departureBoard(); break;
                case 8:  clearNext(); break;
                case 9:  declareEmergency(); break;
                case 10: reportDelay(); break;
                case 11: addRoute(); break;
                case 12: displayNetwork(); break;
                case 13: reachableAirports(); break;
                case 14: fewestStopsRoute(); break;
                case 15: allPossibleRoutes(); break;
                case 90: traceStructures(); break;
                case 0:  break;
                default: cout << "Invalid choice, try again." << endl;
            }
        } while (choice != 0);
    } catch (const InputClosed&) {
        cout << endl << "Input closed. Saving and exiting." << endl;
    }
    save();
}

// ---------- helpers ----------
string FlightSystem::routeText(const vector<int>& path) const {
    string s;
    for (size_t i = 0; i < path.size(); i++) {
        if (i > 0) s += " -> ";
        s += graph.getName(path[i]);
    }
    return s;
}

int FlightSystem::askAirport(const string& prompt) const {
    string name = readName(prompt);
    int i = graph.indexOf(name);
    if (i == -1) cout << "Airport \"" << name << "\" is not in the network." << endl;
    return i;
}

Flight* FlightSystem::askWaitingFlight(const string& prompt, const string& whyNot) const {
    int id = readInt(prompt);
    Flight* f = tree.search(id);
    if (f == NULL)
        cout << "Flight " << id << " not found." << endl;
    else if (!isWaiting(f->status)) {
        cout << "Flight " << id << " is " << statusToString(f->status) << ", " << whyNot << "." << endl;
        return NULL;
    }
    return f;
}

// waiting flights that fly exactly a -> b
void FlightSystem::waitingFlightsOnLeg(int a, int b, vector<Flight*>& out) const {
    out.clear();
    vector<Flight*> all;
    tree.inorder(all);
    for (size_t i = 0; i < all.size(); i++)
        if (isWaiting(all[i]->status) && all[i]->source == graph.getName(a) &&
            all[i]->destination == graph.getName(b))
            out.push_back(all[i]);
}

void FlightSystem::showConnectingRoute(int a, int b) const {
    vector<int> path;
    if (graph.fewestStops(a, b, path))
        cout << "Fewest-stops connecting route: " << routeText(path) << " ("
             << path.size() - 1 << " legs, " << graph.pathKm(path) << " km)" << endl;
    else
        cout << "No connecting route exists between these airports either." << endl;
}

// ---------- flight records (BST) ----------
void FlightSystem::addFlight() {
    Flight f;
    f.id = readInt("Flight ID: ", 1);
    if (tree.search(f.id) != NULL) {
        cout << "Flight ID " << f.id << " already exists! Duplicate rejected." << endl;
        return;
    }
    string src = readName("Source: ");
    string dst = readName("Destination: ");
    int a = graph.indexOf(src), b = graph.indexOf(dst);
    if (a == -1 || b == -1) {
        cout << "Flight " << f.id << " rejected: "
             << (a == -1 ? src : dst) << " is not in the airport network." << endl;
        return;
    }
    if (a == b) {
        cout << "Flight " << f.id << " rejected: source and destination are the same." << endl;
        return;
    }
    if (graph.edgeKm(a, b) == -1) {
        cout << "Flight " << f.id << " rejected: no direct route joins "
             << graph.getName(a) << " and " << graph.getName(b) << "." << endl;
        showConnectingRoute(a, b);
        return;
    }
    f.source = graph.getName(a);
    f.destination = graph.getName(b);
    f.airline  = readName("Airline: ");
    f.depTime  = readTime("Departure (HH:MM): ");
    f.arrTime  = readTime("Arrival (HH:MM): ");
    f.duration = readDuration("Duration in hours (e.g. 1.75): ");
    f.price    = readInt("Ticket price: ", 0);
    f.status   = readNewStatus("Status (Scheduled/Delayed): ");
    f.delay    = (f.status == DELAYED) ? readInt("Delay minutes (1 to 99): ", 1, MAX_DELAY) : 0;
    f.score    = calcScore(f.status, f.delay);

    queue.maxHeapInsert(tree.insert(f));        // the BST stores the record, the queue keeps its pointer
    cout << "Flight " << f.id << " added. Score = " << f.score << endl;
}

void FlightSystem::searchFlight() {
    int id = readInt("Enter Flight ID to search: ");
    Flight* f = tree.search(id);
    if (f == NULL) cout << "Flight " << id << " not found." << endl;
    else { cout << "Flight found!" << endl; printFlight(*f); }
}

void FlightSystem::cancelFlight() {
    Flight* f = askWaitingFlight("Enter Flight ID to cancel: ", "it can not be cancelled");
    if (f == NULL) return;
    queue.remove(f);                            // leave the queue first, the record stays in the BST
    f->status = CANCELLED;
    f->score = 0;
    cout << "Flight " << f->id << " cancelled and removed from the queue." << endl;
}

void FlightSystem::displayAll() const {
    vector<Flight*> all;
    tree.inorder(all);
    if (all.empty()) { cout << "No flights to display." << endl; return; }
    printFlightTable(all);
}

void FlightSystem::flightsInRange() const {
    int lo = readInt("From Flight ID: ");
    int hi = readInt("To Flight ID: ");
    if (lo > hi) swap(lo, hi);
    vector<Flight*> found;
    tree.range(lo, hi, found);
    if (found.empty()) { cout << "No flights with ID from " << lo << " to " << hi << "." << endl; return; }
    printFlightTable(found);
    cout << found.size() << " flight(s) in range." << endl;
}

void FlightSystem::countPerDestination() const {
    vector<DestCount> counts;
    tree.countPerDestination(counts);
    if (counts.empty()) { cout << "No flights." << endl; return; }
    for (size_t i = 0; i < counts.size(); i++)
        cout << counts[i].destination << ": " << counts[i].count << endl;
}

// ---------- runway (priority queue) ----------
void FlightSystem::departureBoard() const {
    if (queue.isEmpty()) { cout << "No flights are waiting." << endl; return; }
    vector<Flight*> order = queue.getTakeoffOrder();
    size_t wFrom = colWidth(order, &Flight::source, 4);
    size_t wTo = colWidth(order, &Flight::destination, 2);
    size_t wAir = colWidth(order, &Flight::airline, 7);
    cout << left << setw(5) << "Pos" << setw(6) << "ID" << setw(wFrom) << "From" << setw(wTo) << "To"
         << setw(wAir) << "Airline" << setw(7) << "Dep" << setw(11) << "Status" << "Score" << endl;
    cout << string(5 + 6 + wFrom + wTo + wAir + 7 + 11 + 5, '-') << endl;
    for (size_t i = 0; i < order.size(); i++) {
        const Flight& f = *order[i];
        cout << left << setw(5) << (i + 1) << setw(6) << f.id << setw(wFrom) << f.source
             << setw(wTo) << f.destination << setw(wAir) << f.airline << setw(7) << f.depTime
             << setw(11) << statusToString(f.status) << f.score << endl;
    }
}

void FlightSystem::clearNext() {
    Flight* f = queue.heapExtractMax();
    if (f == NULL) { cout << "Queue is empty, no flight to clear." << endl; return; }
    f->status = DEPARTED;                       // stays in the BST only
    f->score = 0;
    cout << "Cleared for takeoff, flight " << f->id << " departs:" << endl;
    printFlight(*f);
}

void FlightSystem::declareEmergency() {
    Flight* f = askWaitingFlight("Enter Flight ID: ", "only waiting flights can become an Emergency");
    if (f == NULL) return;
    if (f->status == EMERGENCY) { cout << "Flight " << f->id << " is already an Emergency." << endl; return; }
    f->status = EMERGENCY;                      // change the shared record, then move it up in the queue
    f->score = calcScore(f->status, f->delay);
    queue.heapIncreaseKey(f);
    cout << "Emergency declared for flight " << f->id << ". Score = " << f->score
         << ". It moves up in the queue." << endl;
}

void FlightSystem::reportDelay() {
    Flight* f = askWaitingFlight("Enter Flight ID: ", "delay can only be reported for waiting flights");
    if (f == NULL) return;
    int mins = readInt("Enter delay minutes to add: ");
    if (mins < 1) { cout << "Delay must be at least 1 minute." << endl; return; }
    if (mins > MAX_DELAY - f->delay) {
        cout << "Total delay cannot go above " << MAX_DELAY << " minutes (flight has "
             << f->delay << " already)." << endl;
        return;
    }
    f->delay += mins;
    if (f->status == SCHEDULED) f->status = DELAYED;      // an Emergency keeps its status
    f->score = calcScore(f->status, f->delay);
    queue.heapIncreaseKey(f);
    cout << "Delay added to flight " << f->id << ". Total delay " << f->delay
         << " min, score " << f->score << ". Queue updated." << endl;
}

// ---------- airport network (graph) ----------
void FlightSystem::addRoute() {
    string a = readName("Airport 1: ");
    string b = readName("Airport 2: ");
    int km = readInt("Distance in km: ", 1);
    int r = graph.addRoute(a, b, km);
    if (r == 0)
        cout << "Route added: " << graph.getName(graph.indexOf(a)) << " <-> "
             << graph.getName(graph.indexOf(b)) << " (" << km << " km)." << endl;
    else if (r == 1)
        cout << "Rejected: a route needs two different airports." << endl;
    else if (r == 2)
        cout << "Rejected: a route between " << a << " and " << b << " already exists." << endl;
    else
        cout << "Rejected: distance must be at least 1 km." << endl;
}

void FlightSystem::displayNetwork() const {
    if (graph.airportCount() == 0) { cout << "The network is empty." << endl; return; }
    for (int i = 0; i < graph.airportCount(); i++) {
        cout << graph.getName(i) << ": ";
        const vector<Edge>& e = graph.neighbours(i);
        if (e.empty()) cout << "(no routes)";
        for (size_t k = 0; k < e.size(); k++) {
            if (k > 0) cout << ", ";
            cout << graph.getName(e[k].to) << " (" << e[k].km << " km)";
        }
        cout << endl;
    }
    cout << graph.airportCount() << " airports, " << graph.routeCount() << " routes." << endl;
}

void FlightSystem::reachableAirports() const {
    int s = askAirport("Start airport: ");
    if (s == -1) return;
    vector<int> r = graph.reachable(s);
    if (r.empty()) { cout << "No other airport is reachable from " << graph.getName(s) << "." << endl; return; }
    cout << "Reachable from " << graph.getName(s) << " (BFS order), " << r.size() << " airport(s):" << endl;
    for (size_t i = 0; i < r.size(); i++) cout << "  " << graph.getName(r[i]) << endl;
}

void FlightSystem::fewestStopsRoute() const {
    int s = askAirport("From airport: ");
    if (s == -1) return;
    int d = askAirport("To airport: ");
    if (d == -1) return;
    if (s == d) { cout << "Start and destination are the same airport." << endl; return; }
    vector<int> path;
    if (!graph.fewestStops(s, d, path)) {
        cout << "No route exists from " << graph.getName(s) << " to " << graph.getName(d) << "." << endl;
        return;
    }
    cout << "Fewest-stops route: " << routeText(path) << endl;
    cout << (path.size() - 1) << " leg(s), " << graph.pathKm(path) << " km" << endl;
    for (size_t i = 0; i + 1 < path.size(); i++) {
        cout << "  " << graph.getName(path[i]) << " -> " << graph.getName(path[i + 1])
             << " (" << graph.edgeKm(path[i], path[i + 1]) << " km): ";
        vector<Flight*> fl;
        waitingFlightsOnLeg(path[i], path[i + 1], fl);
        if (fl.empty()) cout << "no waiting flights";
        else {
            cout << "flight";
            for (size_t k = 0; k < fl.size(); k++) cout << (k ? ", " : " ") << fl[k]->id;
        }
        cout << endl;
    }
}

void FlightSystem::allPossibleRoutes() const {
    int s = askAirport("From airport: ");
    if (s == -1) return;
    int d = askAirport("To airport: ");
    if (d == -1) return;
    if (s == d) { cout << "Start and destination are the same airport." << endl; return; }
    vector<Route> routes;
    graph.allRoutes(s, d, routes);
    if (routes.empty()) {
        cout << "No route exists from " << graph.getName(s) << " to " << graph.getName(d) << "." << endl;
        return;
    }
    size_t best = 0;
    for (size_t i = 1; i < routes.size(); i++)
        if (routes[i].km < routes[best].km) best = i;
    cout << routes.size() << " route(s) from " << graph.getName(s) << " to " << graph.getName(d) << ":" << endl;
    for (size_t i = 0; i < routes.size(); i++) {
        cout << (i + 1) << ". " << routeText(routes[i].path) << " | "
             << (routes[i].path.size() - 1) << " leg(s), " << routes[i].km << " km";
        if (i == best) cout << "  <-- shortest";
        cout << endl;
    }
}

// ---------- hidden option 90: arrays for the report traces ----------
void FlightSystem::traceStructures() const {
    cout << "BST preorder (root first): ";
    vector<Flight*> pre;
    tree.preorder(pre);
    for (size_t i = 0; i < pre.size(); i++) cout << pre[i]->id << " ";
    cout << endl << "Heap array A[1.." << queue.getSize() << "] (id:score): ";
    for (int i = 1; i <= queue.getSize(); i++)
        cout << queue.getAt(i)->id << ":" << queue.getAt(i)->score << " ";
    cout << endl;
}
