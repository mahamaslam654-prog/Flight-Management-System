#include <algorithm>
#include "Graph.h"
#include "Validation.h"

int Graph::airportCount() const { return (int)names.size(); }
int Graph::routeCount() const { return (int)routeLog.size(); }
string Graph::getName(int i) const { return names[i]; }
const vector<Edge>& Graph::neighbours(int i) const { return adj[i]; }
const vector<RouteRec>& Graph::routes() const { return routeLog; }

int Graph::indexOf(const string& name) const {
    for (size_t i = 0; i < names.size(); i++)
        if (equalsIgnoreCase(names[i], name)) return (int)i;
    return -1;
}

int Graph::addAirport(const string& name) {
    int i = indexOf(name);
    if (i != -1) return i;
    names.push_back(name);
    adj.push_back(vector<Edge>());
    return (int)names.size() - 1;
}

int Graph::edgeKm(int a, int b) const {
    for (size_t i = 0; i < adj[a].size(); i++)
        if (adj[a][i].to == b) return adj[a][i].km;
    return -1;
}

int Graph::addRoute(const string& a, const string& b, int km) {
    if (km < 1) return 3;
    if (equalsIgnoreCase(a, b)) return 1;
    int i = indexOf(a), j = indexOf(b);
    if (i != -1 && j != -1 && edgeKm(i, j) != -1) return 2;
    i = addAirport(a);
    j = addAirport(b);
    adj[i].push_back(Edge(j, km));
    adj[j].push_back(Edge(i, km));
    RouteRec r = { i, j, km };
    routeLog.push_back(r);
    return 0;
}

// BFS with a vector as the queue. order = visit order, parent[v] = who discovered v.
// Stops as soon as 'stop' is found (pass -1 to visit everything).
void Graph::bfs(int s, int stop, vector<int>& order, vector<int>& parent) const {
    vector<bool> seen(names.size(), false);
    parent.assign(names.size(), -1);
    order.assign(1, s);
    seen[s] = true;
    for (size_t head = 0; head < order.size() && (stop < 0 || !seen[stop]); head++) {
        int u = order[head];
        for (size_t k = 0; k < adj[u].size(); k++) {
            int v = adj[u][k].to;
            if (!seen[v]) {
                seen[v] = true;
                parent[v] = u;
                order.push_back(v);
            }
        }
    }
}

vector<int> Graph::reachable(int start) const {
    vector<int> order, parent;
    bfs(start, -1, order, parent);
    return vector<int>(order.begin() + 1, order.end());
}

bool Graph::fewestStops(int s, int d, vector<int>& path) const {
    vector<int> order, parent;
    bfs(s, d, order, parent);
    if (s != d && parent[d] == -1) return false;
    path.clear();
    for (int v = d; v != -1; v = parent[v]) path.push_back(v);
    reverse(path.begin(), path.end());
    return true;
}

// visited is cleared on the way back so other routes can reuse the airport
void Graph::dfs(int u, int target, vector<bool>& visited, vector<int>& path,
                int km, vector<Route>& out) const {
    if (u == target) {
        Route r;
        r.path = path;
        r.km = km;
        out.push_back(r);
        return;
    }
    visited[u] = true;
    for (size_t k = 0; k < adj[u].size(); k++) {
        int v = adj[u][k].to;
        if (!visited[v]) {
            path.push_back(v);
            dfs(v, target, visited, path, km + adj[u][k].km, out);
            path.pop_back();
        }
    }
    visited[u] = false;
}

void Graph::allRoutes(int s, int d, vector<Route>& out) const {
    out.clear();
    vector<bool> visited(names.size(), false);
    vector<int> path(1, s);
    dfs(s, d, visited, path, 0, out);
}

int Graph::pathKm(const vector<int>& path) const {
    int km = 0;
    for (size_t i = 0; i + 1 < path.size(); i++) km += edgeKm(path[i], path[i + 1]);
    return km;
}
