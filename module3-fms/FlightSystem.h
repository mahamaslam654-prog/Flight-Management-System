#ifndef FLIGHTSYSTEM_H
#define FLIGHTSYSTEM_H

#include <string>
#include "BST.h"
#include "MaxHeap.h"
#include "Graph.h"

// Controller: owns the three structures and runs the menu
class FlightSystem {
private:
    BST tree;            // owns every Flight
    MaxHeap queue;       // Flight* of the waiting flights only
    Graph graph;
    string flightFile;
    string routeFile;

    void load();
    void protectSkippedLines(const string& filename, int skipped) const;
    bool save();
    void showMenu() const;

    string routeText(const vector<int>& path) const;
    int askAirport(const string& prompt) const;          // -1 if unknown (message already shown)
    Flight* askWaitingFlight(const string& prompt, const string& whyNot) const;   // NULL if missing or not waiting
    void showConnectingRoute(int a, int b) const;
    void waitingFlightsOnLeg(int a, int b, vector<Flight*>& out) const;

    // flight records (BST)
    void addFlight();
    void searchFlight();
    void cancelFlight();
    void displayAll() const;
    void flightsInRange() const;
    void countPerDestination() const;

    // runway (priority queue)
    void departureBoard() const;
    void clearNext();
    void declareEmergency();
    void reportDelay();

    // airport network (graph)
    void addRoute();
    void displayNetwork() const;
    void reachableAirports() const;
    void fewestStopsRoute() const;
    void allPossibleRoutes() const;

    void traceStructures() const;     // hidden option 90, prints the BST preorder and heap array

public:
    FlightSystem(const string& flightsFile, const string& routesFile);
    void run();
};

#endif
