#include <algorithm>
#include "BST.h"

BST::BST() : root(NULL), count(0) {}

BST::~BST() { destroy(root); }

// Iterative, so a 100,000-node chain (sorted IDs) can not overflow the stack
void BST::destroy(Node* n) {
    while (n != NULL) {
        if (n->left != NULL) {
            Node* l = n->left;
            n->left = l->right;
            l->right = n;
            n = l;
        } else {
            Node* r = n->right;
            delete n;
            n = r;
        }
    }
}

int BST::size() const { return count; }

Flight* BST::insert(const Flight& f) {
    Node* y = NULL;
    Node* x = root;
    while (x != NULL) {
        y = x;
        if (f.id == x->data.id) return NULL;
        x = (f.id < x->data.id) ? x->left : x->right;
    }
    Node* z = new Node;
    z->data = f;
    if (y == NULL)              root = z;
    else if (f.id < y->data.id) y->left = z;
    else                        y->right = z;
    count++;
    return &z->data;
}

Flight* BST::search(int id) const {
    Node* x = root;
    while (x != NULL && id != x->data.id)
        x = (id < x->data.id) ? x->left : x->right;
    return x == NULL ? NULL : &x->data;
}

void BST::inorderHelper(Node* n, vector<Flight*>& out) const {
    if (n == NULL) return;
    inorderHelper(n->left, out);
    out.push_back(&n->data);
    inorderHelper(n->right, out);
}

void BST::preorderHelper(Node* n, vector<Flight*>& out) const {
    if (n == NULL) return;
    out.push_back(&n->data);
    preorderHelper(n->left, out);
    preorderHelper(n->right, out);
}

void BST::inorder(vector<Flight*>& out) const  { inorderHelper(root, out); }
void BST::preorder(vector<Flight*>& out) const { preorderHelper(root, out); }

// Subtrees that can not hold an id in lo..hi are skipped
void BST::rangeHelper(Node* n, int lo, int hi, vector<Flight*>& out) const {
    if (n == NULL) return;
    if (lo < n->data.id) rangeHelper(n->left, lo, hi, out);
    if (n->data.id >= lo && n->data.id <= hi) out.push_back(&n->data);
    if (hi > n->data.id) rangeHelper(n->right, lo, hi, out);
}

void BST::range(int lo, int hi, vector<Flight*>& out) const {
    rangeHelper(root, lo, hi, out);
}

static bool byName(const DestCount& a, const DestCount& b) { return a.destination < b.destination; }

void BST::countPerDestination(vector<DestCount>& out) const {
    out.clear();
    vector<Flight*> all;
    inorder(all);
    for (size_t i = 0; i < all.size(); i++) {
        size_t k = 0;
        while (k < out.size() && out[k].destination != all[i]->destination) k++;
        if (k == out.size()) {
            DestCount d;
            d.destination = all[i]->destination;
            d.count = 0;
            out.push_back(d);
        }
        out[k].count++;
    }
    sort(out.begin(), out.end(), byName);
}
