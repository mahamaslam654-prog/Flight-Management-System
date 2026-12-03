#include "MaxHeap.h"

MaxHeap::MaxHeap() {
    capacity = INITIAL_CAPACITY;
    A = new Flight[capacity + 1];
    heapSize = 0;
}

MaxHeap::MaxHeap(const MaxHeap& other) {
    capacity = other.capacity;
    heapSize = other.heapSize;
    A = new Flight[capacity + 1];
    for (int i = 1; i <= heapSize; i++)
        A[i] = other.A[i];
}

MaxHeap& MaxHeap::operator=(const MaxHeap& other) {
    if (this != &other) {
        Flight* newArray = new Flight[other.capacity + 1];
        for (int i = 1; i <= other.heapSize; i++)
            newArray[i] = other.A[i];

        delete[] A;
        A = newArray;
        capacity = other.capacity;
        heapSize = other.heapSize;
    }
    return *this;
}

MaxHeap::~MaxHeap() {
    delete[] A;
}

bool MaxHeap::isEmpty() const {
    return heapSize == 0;
}

int MaxHeap::getSize() const {
    return heapSize;
}

bool MaxHeap::contains(int id) const {
    return findIndex(id) != -1;
}

const Flight& MaxHeap::getAt(int i) const {
    return A[i];
}

// depTime is always HH:MM, so comparing it as text works
bool MaxHeap::higher(const Flight& a, const Flight& b) const {
    if (a.score != b.score)
        return a.score > b.score;
    if (a.depTime != b.depTime)
        return a.depTime < b.depTime;
    return a.id < b.id;
}

void MaxHeap::exchange(int i, int j) {
    Flight temp = A[i];
    A[i] = A[j];
    A[j] = temp;
}

void MaxHeap::reserve(int n) {
    if (n <= capacity)
        return;

    int newCapacity = capacity;
    while (newCapacity < n)
        newCapacity = newCapacity * 2;

    Flight* newArray = new Flight[newCapacity + 1];
    for (int i = 1; i <= heapSize; i++)
        newArray[i] = A[i];

    delete[] A;
    A = newArray;
    capacity = newCapacity;
}

// MAX-HEAPIFY
void MaxHeap::maxHeapify(int i) {
    int l = leftChild(i);
    int r = rightChild(i);
    int largest = i;

    if (l <= heapSize && higher(A[l], A[largest]))
        largest = l;
    if (r <= heapSize && higher(A[r], A[largest]))
        largest = r;

    if (largest != i) {
        exchange(i, largest);
        maxHeapify(largest);
    }
}

// BUILD-MAX-HEAP
void MaxHeap::buildMaxHeap(const Flight arr[], int n) {
    reserve(n);
    for (int k = 0; k < n; k++)
        A[k + 1] = arr[k];
    heapSize = n;

    for (int i = heapSize / 2; i >= 1; i--)
        maxHeapify(i);
}

// HEAP-MAXIMUM
bool MaxHeap::heapMaximum(Flight& f) const {
    if (heapSize == 0)
        return false;
    f = A[1];
    return true;
}

// HEAP-EXTRACT-MAX
bool MaxHeap::heapExtractMax(Flight& f) {
    if (heapSize == 0)
        return false;

    f = A[1];
    A[1] = A[heapSize];
    heapSize = heapSize - 1;
    maxHeapify(1);
    return true;
}

// HEAP-INCREASE-KEY, false if the new score is smaller
bool MaxHeap::heapIncreaseKey(int i, int key) {
    if (key < A[i].score)
        return false;

    A[i].score = key;
    while (i > 1 && higher(A[i], A[parent(i)])) {
        exchange(i, parent(i));
        i = parent(i);
    }
    return true;
}

// MAX-HEAP-INSERT
int MaxHeap::maxHeapInsert(const Flight& f) {
    if (findIndex(f.id) != -1)
        return 1;

    int key = calcScore(f.status, f.delay);

    reserve(heapSize + 1);
    heapSize = heapSize + 1;
    A[heapSize] = f;
    A[heapSize].score = NEG_INF;
    heapIncreaseKey(heapSize, key);
    return 0;
}

int MaxHeap::findIndex(int id) const {
    for (int i = 1; i <= heapSize; i++) {
        if (A[i].id == id)
            return i;
    }
    return -1;
}

int MaxHeap::declareEmergency(int id) {
    int i = findIndex(id);
    if (i == -1)
        return 1;
    if (A[i].status == EMERGENCY)
        return 2;

    A[i].status = EMERGENCY;
    heapIncreaseKey(i, calcScore(A[i].status, A[i].delay));
    return 0;
}

int MaxHeap::reportDelay(int id, int mins) {
    int i = findIndex(id);
    if (i == -1)
        return 1;
    if (mins < 1)
        return 2;
    if (mins > MAX_DELAY - A[i].delay)     // avoids overflow
        return 3;

    A[i].delay = A[i].delay + mins;
    if (A[i].status == SCHEDULED)
        A[i].status = DELAYED;
    heapIncreaseKey(i, calcScore(A[i].status, A[i].delay));
    return 0;
}

// extracts from a copy so the real queue stays the same
vector<Flight> MaxHeap::getTakeoffOrder() const {
    MaxHeap temp(*this);
    vector<Flight> order;
    order.reserve(heapSize);

    Flight f;
    while (temp.heapExtractMax(f))
        order.push_back(f);
    return order;
}
