# Flood Data Manager — Red-Black Tree in C++

A console application that stores Pakistan flood records in a **self-balancing Red-Black Tree**,
keeping them sorted and searchable as records are inserted and deleted.
Built for the **Data Structures & Algorithms** course, BS Computer Engineering, Bahria University Islamabad.

## Why a Red-Black Tree?

Flood records arrive in no particular order. A plain BST can degrade to a linked list (O(n) operations),
while a Red-Black Tree guarantees **O(log n)** insert, delete and search by keeping the tree balanced through
recolouring and rotations.

## Features

- Load records from `data/flood_data.txt` on start-up
- Insert a record (with automatic rebalancing)
- Delete a record by **Zone ID + Date**
- In-order display: records sorted by key
- Save back to file (also on exit)

Each record holds: `ZoneID | District | River | Date | FloodLevel | DamageScore | Casualties`

```
Z1|Dadu|Indus|2020-07-25|7|85|30
Z3|Charsadda|Kabul|2021-08-18|10|140|65
Z4|Swat|Swat|2023-07-02|6|60|12
```

## Project structure

```
src/
├── RBTree.h     FloodRecord struct, Node and RBTree class declarations
├── RBTree.cpp   Insert / delete with fix-up rotations, traversal, file I/O
└── main.cpp     Menu-driven console interface
data/flood_data.txt   Sample dataset
docs/report.pdf       Assignment report
Makefile
```

## Build and run

```bash
make          # builds ./flood_app
make run      # runs it inside data/ so it finds flood_data.txt
```

or manually:

```bash
g++ -std=c++17 -o flood_app src/main.cpp src/RBTree.cpp
cd data && ../flood_app
```

## Example

```
1. Insert
2. Delete
3. Display
4. Save
5. Exit
Enter choice: 3
Z1 | Dadu | Indus | 2020-07-25 | 7 | 85 | 30
Z3 | Charsadda | Kabul | 2021-08-18 | 10 | 140 | 65
...
```
