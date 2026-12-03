#ifndef BST_H
#define BST_H

#include <string>
#include <vector>
#include "Flight.h"

struct DestCount {
    string destination;
    int count;
};

// Keyed by Flight ID. The BST owns every Flight; nodes are never moved or freed
// while the program runs, so the queue can safely keep Flight* pointers.
class BST {
private:
    struct Node {
        Flight data;
        Node* left;
        Node* right;
        Node() : left(NULL), right(NULL) {}
    };
    Node* root;
    int count;

    BST(const BST&);
    BST& operator=(const BST&);

    void destroy(Node* n);
    void inorderHelper(Node* n, vector<Flight*>& out) const;
    void preorderHelper(Node* n, vector<Flight*>& out) const;
    void rangeHelper(Node* n, int lo, int hi, vector<Flight*>& out) const;

public:
    BST();
    ~BST();

    int size() const;
    Flight* insert(const Flight& f);       // NULL if the id already exists
    Flight* search(int id) const;          // NULL if not found

    void inorder(vector<Flight*>& out) const;
    void preorder(vector<Flight*>& out) const;
    void range(int lo, int hi, vector<Flight*>& out) const;
    void countPerDestination(vector<DestCount>& out) const;
};

#endif
