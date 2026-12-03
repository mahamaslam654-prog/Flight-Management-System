#ifndef FILEHANDLER_H
#define FILEHANDLER_H

#include <string>
#include "BST.h"
#include "Graph.h"

// Both loaders return the number loaded, or -1 if the file is not found.
// Bad lines are skipped with a message and counted in 'skipped'.
int loadRoutes(Graph& graph, const string& filename, int& skipped);

// A flight is only accepted if a direct route joins its two airports, so load routes first.
int loadFlights(BST& tree, Graph& graph, const string& filename, int& skipped);

// copies filename to filename + ".bak" so skipped lines are not lost when the file is saved again
bool backupFile(const string& filename);

bool saveRoutes(const Graph& graph, const string& filename);
bool saveFlights(const BST& tree, const string& filename);

#endif
