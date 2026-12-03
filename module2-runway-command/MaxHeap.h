// array heap, 1-indexed (A[0] is not used)

#ifndef MAXHEAP_H
#define MAXHEAP_H

#include <vector>
#include "Flight.h"

const int INITIAL_CAPACITY = 100;
const int NEG_INF = -1;      // real scores are 100 or more

class MaxHeap {
private:
    Flight* A;
    int capacity;
    int heapSize;

    int parent(int i) const     { return i / 2; }
    int leftChild(int i) const  { return 2 * i; }
    int rightChild(int i) const { return 2 * i + 1; }

    bool higher(const Flight& a, const Flight& b) const;   // score, then dep time, then id
    void exchange(int i, int j);
    void reserve(int n);
    void maxHeapify(int i);
    bool heapIncreaseKey(int i, int key);
    int findIndex(int id) const;            // -1 if not found

public:
    MaxHeap();
    MaxHeap(const MaxHeap& other);
    MaxHeap& operator=(const MaxHeap& other);
    ~MaxHeap();

    bool isEmpty() const;
    int getSize() const;
    bool contains(int id) const;
    const Flight& getAt(int i) const;       // 1 to heapSize

    void buildMaxHeap(const Flight arr[], int n);
    bool heapMaximum(Flight& f) const;
    bool heapExtractMax(Flight& f);
    int maxHeapInsert(const Flight& f);     // 0 ok, 1 duplicate id

    int declareEmergency(int id);           // 0 ok, 1 not found, 2 already emergency
    int reportDelay(int id, int mins);      // 0 ok, 1 not found, 2 mins < 1, 3 total > MAX_DELAY

    vector<Flight> getTakeoffOrder() const;
};

#endif
