// FileHandler.h
// save and load flights.txt

#ifndef FILEHANDLER_H
#define FILEHANDLER_H

#include <string>
#include "BST.h"

int loadFromFile(BST& tree, string filename);   // returns -1 if file not found
void saveToFile(BST& tree, string filename);

#endif
