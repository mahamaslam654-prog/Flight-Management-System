# Flight Management System (BST)

DSA Lab - Module 1. A C++ console program that stores flight records in a Binary Search Tree. Flight ID is the key, so IDs are unique and inorder traversal always prints them in ascending order.

## Features
- Add flight (duplicate IDs are rejected)
- Search flight by ID (clear message if the ID does not exist)
- Delete flight by ID (leaf, one child, two children)
- Display all flights (inorder traversal)
- Calculate ETA = departure + duration, and mark flight On-Time / Early / Delayed (works across midnight too)
- Surprise feature: find all flights going to a city and show the cheapest one
- Save to / load from flights.txt (loads automatically at start)

## How the tree is built
- Each node (`NodeType`) has `data`, `left`, `right` and `parent`
- Smaller ID goes left, bigger ID goes right
- Insert and search are done with loops, display/save/destructor use recursion
- Delete uses the inorder successor when the node has two children
- Records are saved in preorder so the same tree shape is made again when loaded

## Files
- `Flight.h / Flight.cpp` - flight record (ItemType), tree node (NodeType), time helpers and input checking
- `BST.h / BST.cpp` - the BST class (insert, search, delete, traversals, ETA, surprise feature)
- `FileHandler.h / FileHandler.cpp` - save and load flights.txt
- `main.cpp` - menu and main program
- `flights.txt` - sample records

## How to run
```
g++ main.cpp Flight.cpp BST.cpp FileHandler.cpp -o flights
./flights
```
(in Visual Studio just add all the .h and .cpp files to the project and run)

Keep `flights.txt` in the same folder as the program.

## Input rules when adding a flight
- Flight ID and price must be whole numbers (ID greater than 0)
- Names (source, destination, airline) are one word, no spaces and no commas: use `AirBlue` not `Air Blue`
- Time format is HH:MM (24 hour), e.g. `09:30`
- Duration can be typed as `1:45` or `1.75`
- Status is Scheduled, Delayed or Cancelled (any letter case)
- Wrong input is rejected with a message and asked again, the program does not crash

## File format
One flight per line, no commas inside fields:
```
101,Lahore,Karachi,PIA,09:30,11:15,1:45/1.75,18000,Scheduled
```
Order: ID, source, destination, airline, departure, arrival, duration, price, status

Blank lines are ignored and invalid lines are skipped with a message while loading.

## Testing the deletion cases
The sample `flights.txt` builds a tree with root 101 (50 and 150 below it, then 30, 70, 120, 180).
- Leaf: delete 30
- Two children: delete 50 (or 101)
- One child: first add a flight with ID 10 (it becomes the only child of 30), then delete 30

To test each case independently, close the program without saving and run it again, so the same initial tree is rebuilt from `flights.txt`.
