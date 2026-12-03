// BST.h
// Binary Search Tree class (key = Flight ID)

#ifndef BST_H
#define BST_H

#include <fstream>
#include "Flight.h"

class BST {
private:
    NodeType* root;

    void transplant(NodeType* u, NodeType* v);   // used in delete
    NodeType* minimum(NodeType* x);              // smallest node of a subtree
    void destroy(NodeType* n);                   // used in destructor

public:
    BST();
    ~BST();

    NodeType* getRoot();

    // traversals
    void inorder(NodeType* n);
    void preorder(NodeType* n, ofstream& fout);
    void postorder(NodeType* n);

    // main operations
    bool insert(ItemType item);
    NodeType* search(NodeType* x, int id);
    bool Delete(int id);

    // printing
    void printRow(NodeType* n);
    void printHeader();

    // ETA feature
    void showETA(NodeType* n);

    // surprise feature
    void findByDestination(NodeType* n, string city, int& count, NodeType*& cheapest);
};

#endif
