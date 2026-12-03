# Integrated Flight Management System

Data Structures and Algorithms final project (C++): BST + Priority Queue (max-heap) + Graph (BFS/DFS).
Group: Maham (W22BSCS002), Ariba Javed (F23BSCS043)

## Classes
| Class | Files | Job |
| --- | --- | --- |
| BST | BST.h / BST.cpp | Owns every Flight record, keyed by Flight ID. Range and per-destination queries. |
| MaxHeap | MaxHeap.h / MaxHeap.cpp | Array-based max-heap of `Flight*` (shared with the BST). |
| Graph | Graph.h / Graph.cpp | Airports and routes as a weighted adjacency list. BFS and DFS. |
| FlightSystem | FlightSystem.h / FlightSystem.cpp | Controller: menu and the integration rules. |
| Helpers | Flight, Validation, FileHandler | Flight record and score, input checks, file load/save/backup. |

No `std::map` and no `std::priority_queue` are used.

## Compile and run
    g++ -std=c++11 -Wall -o fms main.cpp FlightSystem.cpp FileHandler.cpp BST.cpp MaxHeap.cpp Graph.cpp Flight.cpp Validation.cpp
    ./fms

Run it from the folder that contains `flights.txt` and `routes.txt`.
Both files are loaded at startup and saved when you choose 0 (or when input ends, e.g. Ctrl+D).
(Visual Studio: add all .h and .cpp files to one project and run.)

## Menu
1-6 flight records (BST), 7-10 runway (priority queue), 11-15 airport network (graph), 0 save and exit.
Hidden option 90 prints the BST preorder and the heap array (used for the report traces).

## Data files
- `routes.txt`: `Airport1,Airport2,km`
- `flights.txt`: `ID,Source,Destination,Airline,Departure,Arrival,Duration,Price,Status,Delay,Score`
  (the Score column is ignored on load, the program recalculates it)

Blank lines, spaces around fields and Windows line endings are fine. Airport names ignore letter case and may
contain spaces, but not commas.

Routes load first, because a flight is only accepted if a direct route joins its two airports. A bad line
(wrong field count, bad number/time/status, duplicate ID or route, route to the same airport, flight without a
direct route) is skipped with a message giving the line number and reason. When anything is skipped, the original
file is first copied to `flights.txt.bak` / `routes.txt.bak` so nothing is lost on save.

## Rules in the code
- Flights are created once by the BST; the queue stores pointers to the same records.
- A flight is added only if its ID is unique and a direct route joins its airports; otherwise the fewest-stops route is shown.
- Waiting flights (Scheduled/Delayed/Emergency) are in the BST and the queue. Takeoff makes a flight Departed (BST only). Cancel makes it Cancelled (BST only, record kept).
- Priority score = 300/200/100 + delay minutes (max 99). Ties: earlier departure, then lower ID.
- Add Route rejects a route from an airport to itself, a duplicate route (either direction) and a distance below 1 km.
- When two routes have the same number of legs, BFS picks the one whose neighbour was added to the network first.

## Test results (project sheet data)
| Task | Expected | Result |
| --- | --- | --- |
| 1 Load | 8 airports, 9 flights, 7 waiting | matches |
| 2 Range 203-207, count per destination | 5 flights; Gwadar 1, Islamabad 1, Karachi 3, Lahore 2, Quetta 1, Skardu 1 | matches |
| 3 Departure board | 205, 203, 206, 202, 201, 204, 207 | matches |
| 4 Reachable from Multan | all 7 other airports | matches |
| 5 All routes Multan to Skardu | 4 routes, shortest 2190 km | matches |
| 6 Fewest stops Multan to Skardu | Multan-Karachi-Lahore-Skardu, 3 legs, 2300 km, flights 205, 206, 204 | matches |
| 7 Delay 201 by 30, emergency 204, clear next | 204 departs; board 205, 201, 203, 206, 202, 207 | matches |
| 8 Add 210 Multan to Skardu | rejected, suggests Multan-Karachi-Lahore-Skardu | matches |
| 9 Add route Lahore-Multan 310, repeat 5 and 6 | 7 routes; Multan-Lahore-Skardu, 2 legs, 830 km | matches |
| 10 Save, restart, duplicate 205, missing 999 | board unchanged, both rejected with messages | matches |

The program also ran clean under AddressSanitizer and UBSan.

## Known limits
- Cancel, Delay and Emergency find the flight inside the heap with a linear scan (O(n)); the BST search before it is O(log n) on average.
- The BST is not self-balancing: sorted IDs make it a chain (O(n) search). Deleting the tree is iterative, so a chain of 100,000+ flights is safe, but display, range and save recurse as deep as the tree is tall.
- "All Possible Routes" lists every simple path, so on a large dense network it can take very long (the BFS vs DFS trade-off).
