#include "MaxHeap.h"

MaxHeap::MaxHeap() : A(new Flight*[INITIAL_CAPACITY + 1]), capacity(INITIAL_CAPACITY), heapSize(0) {}

MaxHeap::MaxHeap(const MaxHeap& other)
    : A(new Flight*[other.capacity + 1]), capacity(other.capacity), heapSize(other.heapSize) {
    for (int i = 1; i <= heapSize; i++) A[i] = other.A[i];
}

MaxHeap::~MaxHeap() { delete[] A; }

bool MaxHeap::isEmpty() const { return heapSize == 0; }
int MaxHeap::getSize() const { return heapSize; }
Flight* MaxHeap::getAt(int i) const { return A[i]; }

bool MaxHeap::higher(const Flight* a, const Flight* b) const {
    if (a->score != b->score) return a->score > b->score;
    if (a->depTime != b->depTime) return a->depTime < b->depTime;   // "HH:MM" compares correctly as text
    return a->id < b->id;
}

void MaxHeap::exchange(int i, int j) {
    Flight* t = A[i];
    A[i] = A[j];
    A[j] = t;
}

void MaxHeap::reserve(int n) {
    if (n <= capacity) return;
    int newCapacity = capacity;
    while (newCapacity < n) newCapacity *= 2;
    Flight** bigger = new Flight*[newCapacity + 1];
    for (int i = 1; i <= heapSize; i++) bigger[i] = A[i];
    delete[] A;
    A = bigger;
    capacity = newCapacity;
}

int MaxHeap::findIndex(const Flight* f) const {
    for (int i = 1; i <= heapSize; i++)
        if (A[i] == f) return i;
    return -1;
}

void MaxHeap::maxHeapify(int i) {
    int l = leftChild(i), r = rightChild(i), largest = i;
    if (l <= heapSize && higher(A[l], A[largest])) largest = l;
    if (r <= heapSize && higher(A[r], A[largest])) largest = r;
    if (largest != i) {
        exchange(i, largest);
        maxHeapify(largest);
    }
}

void MaxHeap::siftUp(int i) {
    while (i > 1 && higher(A[i], A[parent(i)])) {
        exchange(i, parent(i));
        i = parent(i);
    }
}

void MaxHeap::buildMaxHeap(const vector<Flight*>& flights) {
    int n = (int)flights.size();
    reserve(n);
    for (int k = 0; k < n; k++) A[k + 1] = flights[k];
    heapSize = n;
    for (int i = heapSize / 2; i >= 1; i--) maxHeapify(i);
}

Flight* MaxHeap::heapMaximum() const {
    return heapSize == 0 ? NULL : A[1];
}

Flight* MaxHeap::heapExtractMax() {
    if (heapSize == 0) return NULL;
    Flight* top = A[1];
    A[1] = A[heapSize--];
    maxHeapify(1);
    return top;
}

void MaxHeap::maxHeapInsert(Flight* f) {
    reserve(heapSize + 1);
    A[++heapSize] = f;
    siftUp(heapSize);
}

bool MaxHeap::heapIncreaseKey(Flight* f) {
    int i = findIndex(f);
    if (i == -1) return false;
    siftUp(i);
    return true;
}

bool MaxHeap::remove(Flight* f) {
    int i = findIndex(f);
    if (i == -1) return false;
    A[i] = A[heapSize--];
    if (i <= heapSize) {
        maxHeapify(i);
        siftUp(i);
    }
    return true;
}

vector<Flight*> MaxHeap::getTakeoffOrder() const {
    MaxHeap temp(*this);
    vector<Flight*> order;
    Flight* f;
    while ((f = temp.heapExtractMax()) != NULL) order.push_back(f);
    return order;
}
