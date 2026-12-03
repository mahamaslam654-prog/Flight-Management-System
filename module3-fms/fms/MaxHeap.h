#ifndef MAXHEAP_H
#define MAXHEAP_H

#include <vector>
#include "Flight.h"

const int INITIAL_CAPACITY = 100;

// Array-based max-heap of Flight pointers. A[1] is the next flight to take off; A[0] is unused.
// The heap does not own the flights, the BST does.
class MaxHeap {
private:
    Flight** A;
    int capacity;
    int heapSize;

    int parent(int i) const     { return i / 2; }
    int leftChild(int i) const  { return 2 * i; }
    int rightChild(int i) const { return 2 * i + 1; }

    MaxHeap& operator=(const MaxHeap&);

    bool higher(const Flight* a, const Flight* b) const;   // score, then earlier departure, then lower id
    void exchange(int i, int j);
    void reserve(int n);
    void maxHeapify(int i);
    void siftUp(int i);
    int findIndex(const Flight* f) const;

public:
    MaxHeap();
    MaxHeap(const MaxHeap& other);
    ~MaxHeap();

    bool isEmpty() const;
    int getSize() const;
    Flight* getAt(int i) const;                          // 1..heapSize, for traces

    void buildMaxHeap(const vector<Flight*>& flights);
    Flight* heapMaximum() const;                         // NULL if empty
    Flight* heapExtractMax();                            // NULL if empty
    void maxHeapInsert(Flight* f);
    bool heapIncreaseKey(Flight* f);                     // call after f->score was raised
    bool remove(Flight* f);

    vector<Flight*> getTakeoffOrder() const;             // works on a copy
};

#endif
