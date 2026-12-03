#ifndef GRAPH_H
#define GRAPH_H

#include <string>
#include <vector>
using namespace std;

struct Edge {
    int to;
    int km;
    Edge(int t, int k) : to(t), km(k) {}
};

struct RouteRec {            // routes in the order they were added (used for saving)
    int a, b, km;
};

struct Route {               // one complete path found by DFS
    vector<int> path;
    int km;
};

// Airports are vertices, routes are two-way weighted edges stored as an adjacency list
class Graph {
private:
    vector<string> names;
    vector< vector<Edge> > adj;
    vector<RouteRec> routeLog;

    void bfs(int s, int stop, vector<int>& order, vector<int>& parent) const;
    void dfs(int u, int target, vector<bool>& visited, vector<int>& path,
             int km, vector<Route>& out) const;

public:
    int airportCount() const;
    int routeCount() const;
    string getName(int i) const;
    int indexOf(const string& name) const;               // -1 if unknown, ignores letter case
    int addAirport(const string& name);
    int addRoute(const string& a, const string& b, int km);   // 0 ok, 1 same airport, 2 duplicate, 3 km below 1
    int edgeKm(int a, int b) const;                      // -1 if no direct route
    const vector<Edge>& neighbours(int i) const;
    const vector<RouteRec>& routes() const;

    vector<int> reachable(int start) const;                      // BFS order, start not included
    bool fewestStops(int s, int d, vector<int>& path) const;     // BFS + parent array
    void allRoutes(int s, int d, vector<Route>& out) const;      // DFS + backtracking
    int pathKm(const vector<int>& path) const;
};

#endif
