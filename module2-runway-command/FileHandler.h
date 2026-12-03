#ifndef FILEHANDLER_H
#define FILEHANDLER_H

#include <string>
#include "MaxHeap.h"

// returns how many flights were loaded, -1 if the file is not found
int loadFromFile(MaxHeap& heap, const string& filename);

// returns false if the file could not be written
bool saveToFile(const MaxHeap& heap, const string& filename);

#endif
