# Runway Command (Flight Management System - Module 2)

DSA Lab - Module 2. A C++ console program for one runway. Flights wait in a priority queue made with an array-based Max-Heap that I wrote myself. The flight with the highest priority score is always at the top and takes off next.

## Priority rule
Priority Score = Base Score + Delay Minutes (calculated by the program, never typed by the user)

| Status    | Base Score |
|-----------|-----------|
| Emergency | 300 |
| Delayed   | 200 |
| Scheduled | 100 |

- Delay minutes can not go above 99, so a flight never overtakes a higher status
- Equal score: earlier departure time goes first, then lower Flight ID
- A flight's priority never drops while it is waiting

## Features
- Register flight (MAX-HEAP-INSERT, duplicate IDs rejected as soon as the ID is typed, score shown)
- View next flight (HEAP-MAXIMUM, does not remove it)
- Clear flight for takeoff (HEAP-EXTRACT-MAX, clear message if the queue is empty)
- Declare emergency (HEAP-INCREASE-KEY, rejected if already emergency)
- Report delay (HEAP-INCREASE-KEY, 0 minutes rejected, total above 99 rejected)
- Display departure board (works on a copy, real queue is not changed)
- Flights are loaded from priority_flights.txt at start and saved on exit

## Input checking
- Every question is asked again until the answer is valid, so wrong input can not hang or crash the program
- A letter typed at the menu just shows "Invalid choice"
- Names can have spaces (`Air Blue`) but not commas; times can be `9:30` or `09:30` (stored as `09:30`)
- Flight ID must be 1 or more, price 0 or more, duration more than 0 and up to 24 hours
- If the input ends (Ctrl+D / Ctrl+Z), the program still saves the queue before it exits
- The queue grows as needed (starts at 100 flights, then doubles), so no flight is ever dropped

## Data file checks
When `priority_flights.txt` is loaded, blank lines are ignored. A line is skipped, with a message that shows the line number and the reason, if:
- it does not have 11 fields, or a name (empty) / number / time / status is not valid
- delay is not between 0 and 99, or does not match the status (Scheduled needs 0, Delayed needs 1 or more)
- the Flight ID is a duplicate of an earlier line

Skipped lines are not written back when the program saves on exit. The score column in the file is ignored, the program calculates it again.

## Files
- `Flight.h / Flight.cpp` - flight record, status enum and score calculation
- `Validation.h / Validation.cpp` - checks for numbers, times, durations and names
- `MaxHeap.h / MaxHeap.cpp` - the heap (MAX-HEAPIFY, BUILD-MAX-HEAP, HEAP-MAXIMUM, HEAP-EXTRACT-MAX, HEAP-INCREASE-KEY, MAX-HEAP-INSERT)
- `FileHandler.h / FileHandler.cpp` - load and save using ifstream / ofstream
- `main.cpp` - menu and main program
- `priority_flights.txt` - sample test data

## How to run
```
g++ -std=c++98 main.cpp Flight.cpp Validation.cpp MaxHeap.cpp FileHandler.cpp -o runway
./runway
```
(in Visual Studio add all .h and .cpp files to the project and run)

Keep `priority_flights.txt` in the same folder as the program.

## File format
```
201,Lahore,Karachi,PIA,09:30,11:15,1.75,18000,Scheduled,0,100
```
Order: ID, source, destination, airline, departure, arrival, duration, price, status, delay minutes, score

## Notes
- Written in standard C++98 (no C++11 features), so it builds with any compiler setting
- Time format is HH:MM (24 hour)
- Do not put commas inside any field
