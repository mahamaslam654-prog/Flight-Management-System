// BST.cpp
// All BST functions are written here

#include <iostream>
#include <iomanip>
#include "BST.h"

BST::BST() {
    root = NULL;
}

BST::~BST() {
    destroy(root);
}

// postorder: children first then the node
void BST::destroy(NodeType* n) {
    if (n != NULL) {
        destroy(n->left);
        destroy(n->right);
        delete n;
    }
}

NodeType* BST::getRoot() {
    return root;
}

// ---------- helpers for delete ----------

// replaces subtree u with subtree v
void BST::transplant(NodeType* u, NodeType* v) {
    if (u->parent == NULL)
        root = v;
    else if (u == u->parent->left)
        u->parent->left = v;
    else
        u->parent->right = v;
    if (v != NULL)
        v->parent = u->parent;
}

// leftmost node = smallest ID
NodeType* BST::minimum(NodeType* x) {
    while (x->left != NULL)
        x = x->left;
    return x;
}

// ---------- traversals ----------

// Left Root Right (ascending order of ID)
void BST::inorder(NodeType* n) {
    if (n != NULL) {
        inorder(n->left);
        printRow(n);
        inorder(n->right);
    }
}

// Root Left Right (used for saving)
void BST::preorder(NodeType* n, ofstream& fout) {
    if (n != NULL) {
        fout << n->data.id << "," << n->data.source << ","
             << n->data.destination << "," << n->data.airline << ","
             << n->data.depTime << "," << n->data.arrTime << ","
             << durationToText(n->data.duration) << "/" << n->data.duration << ","
             << n->data.price << "," << n->data.status << endl;
        preorder(n->left, fout);
        preorder(n->right, fout);
    }
}

// Left Right Root
void BST::postorder(NodeType* n) {
    if (n != NULL) {
        postorder(n->left);
        postorder(n->right);
        cout << n->data.id << " ";
    }
}

// ---------- insert ----------
// returns false if the flight id already exists
bool BST::insert(ItemType item) {
    NodeType* z = new NodeType;
    z->data = item;
    z->left = NULL;
    z->right = NULL;
    z->parent = NULL;

    NodeType* y = NULL;
    NodeType* x = root;

    while (x != NULL) {
        y = x;
        if (z->data.id == x->data.id) {   // duplicate
            delete z;
            return false;
        }
        if (z->data.id < x->data.id)
            x = x->left;
        else
            x = x->right;
    }

    z->parent = y;
    if (y == NULL)
        root = z;                         // tree was empty
    else if (z->data.id < y->data.id)
        y->left = z;
    else
        y->right = z;
    return true;
}

// ---------- search ----------
NodeType* BST::search(NodeType* x, int id) {
    while (x != NULL && id != x->data.id) {
        if (id < x->data.id)
            x = x->left;
        else
            x = x->right;
    }
    return x;      // NULL if not found
}

// ---------- delete ----------
bool BST::Delete(int id) {
    NodeType* z = search(root, id);
    if (z == NULL)
        return false;

    if (z->left == NULL) {
        // leaf or only right child
        transplant(z, z->right);
    }
    else if (z->right == NULL) {
        // only left child
        transplant(z, z->left);
    }
    else {
        // two children -> use inorder successor
        NodeType* y = minimum(z->right);
        if (y->parent != z) {
            transplant(y, y->right);
            y->right = z->right;
            y->right->parent = y;
        }
        transplant(z, y);
        y->left = z->left;
        y->left->parent = y;
    }
    delete z;
    return true;
}

// ---------- printing ----------
void BST::printRow(NodeType* n) {
    cout << left << setw(6) << n->data.id
         << setw(12) << n->data.source
         << setw(12) << n->data.destination
         << setw(12) << n->data.airline
         << setw(8) << n->data.depTime
         << setw(8) << n->data.arrTime
         << setw(8) << durationToText(n->data.duration)
         << setw(8) << n->data.price
         << n->data.status << endl;
}

void BST::printHeader() {
    cout << left << setw(6) << "ID" << setw(12) << "From" << setw(12) << "To"
         << setw(12) << "Airline" << setw(8) << "Dep" << setw(8) << "Arr"
         << setw(8) << "Dur" << setw(8) << "Price" << "Status" << endl;
    cout << "-----------------------------------------------------------------------" << endl;
}

// ---------- ETA (inorder so it comes in sorted order) ----------
void BST::showETA(NodeType* n) {
    if (n != NULL) {
        showETA(n->left);

        int eta = toMinutes(n->data.depTime) + (int)(n->data.duration * 60 + 0.5);
        int sched = toMinutes(n->data.arrTime);
        // difference on the 24 hour clock, so it also works across midnight
        // (e.g. ETA 00:05 vs scheduled 23:50 is 15 min late, not "early")
        int diff = ((eta - sched) % 1440 + 1440) % 1440;   // 0 .. 1439
        if (diff > 720) diff -= 1440;                      // -720 .. 720
        string result;
        if (diff < 0) result = "Early";
        else if (diff == 0) result = "On-Time";
        else result = "Delayed";

        cout << left << setw(6) << n->data.id
             << setw(8) << n->data.depTime
             << setw(8) << durationToText(n->data.duration)
             << setw(8) << toTime(eta)
             << setw(8) << n->data.arrTime
             << result << endl;

        showETA(n->right);
    }
}

// ---------- SURPRISE FEATURE ----------
// find all flights going to a city + the cheapest one
void BST::findByDestination(NodeType* n, string city, int& count, NodeType*& cheapest) {
    if (n != NULL) {
        findByDestination(n->left, city, count, cheapest);

        if (n->data.destination == city) {
            if (count == 0) printHeader();
            printRow(n);
            count++;
            if (cheapest == NULL || n->data.price < cheapest->data.price)
                cheapest = n;
        }

        findByDestination(n->right, city, count, cheapest);
    }
}
