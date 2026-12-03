# Flight Management System

A C++ Data Structures & Algorithms project built in three modules. Each module is a standalone program in its own folder, and each folder has its own README with more detail.

| Module | Folder | Main data structure | Standard |
|---|---|---|---|
| 1 | `module1-flight-management` | Binary search tree of flights | C++11 |
| 2 | `module2-runway-command` | Max-heap priority queue (Runway Command) | C++98 |
| 3 | `module3-fms` | BST + max-heap + route graph, combined | C++ |

## Module 1: Flight Management System (BST)

A binary search tree keyed by flight ID.

- Nodes carry a parent pointer; deletion uses the `transplant` technique.
- Search by flight ID, search by destination, and estimated arrival time (ETA).
- Flights are loaded from and saved to `flights.txt`.

## Module 2: Runway Command (priority queue)

A runway priority queue that decides which flight takes off next.

- Array-based max-heap holding `Flight` values, with `maxHeapify`, `buildMaxHeap`, `heapIncreaseKey` and `maxHeapInsert`.
- Flights can be declared an emergency or have a delay reported, which raises their priority.
- Input validation is in `Validation.h/.cpp`. Data is stored in `priority_flights.txt`.

## Module 3: Complete system (`fms`)

Combines everything into one program, controlled by a `FlightSystem` class.

- **BST** owns all flight records, keyed by flight ID.
- **Max-heap** of pointers to those flights gives the takeoff order.
- **Graph** (adjacency list) of routes, using BFS for the route with the fewest stops and DFS with backtracking for all possible routes.
- Flights are loaded from `flights.txt`, and routes from `routes.txt`.

### Takeoff priority

Each flight gets a score. Higher scores take off first.

| Status | Base score |
|---|---|
| Emergency | 300 |
| Delayed | 200 |
| Scheduled | 100 |

The delay (up to 99) is added to the base score. If two flights have the same score, the earlier departure time (`HH:MM`) goes first, then the lower flight ID.

## Build and run

You need a C++ compiler such as `g++`. Open a terminal inside a module folder, then run the matching command.

```
# Module 1
g++ -std=c++11 *.cpp -o module1

# Module 2
g++ -std=c++98 *.cpp -o module2

# Module 3
g++ *.cpp -o fms
```

Run the program from the same folder so it can find its `.txt` data files:

```
module1        (Windows: module1.exe)
```

## Repository layout

```
Flight-Management-System/
├── module1-flight-management/
├── module2-runway-command/
└── module3-fms/
```
