# CSC122 Final Project: Reservation Seating Algorithm (Spring 2025)

## Team
- Jeremiah Naughton (main.cpp, table.h, reservationTest.cpp)
- Liam Hancock (party.h, partyImp.cpp, cafeTest.cpp) [Liam's GitHub](https://github.com/wchancock7)
- Matthew Yuan (cafe.h, cafe.cpp, tableTest.cpp)
- Dalton Cannon (reservation.h, reservation.cpp, partyTest.cpp)

## Description

### Overview

This program takes a file specifying table availability at a venue and pending party reservations, and attempts to seat every party according to the following rules and constraints:

### Seating Rules & Constraints

- Parties may be split across at most two tables.
- Parties will not share tables.
- Single-table seating is prioritized wherever possible.

### Algorithm Overview

#### Ordering (Greedy Heuristic):

- Tables and parties are sorted smallest to largest.
- This ordering acts as a simple greedy heuristic: small tables are used first, and smaller parties are seated before larger ones.

#### Recursive Search with Backtracking:

- For each party, the algorithm first attempts to seat it at the smallest available single table that fits.
- If no single table can accommodate the party, the algorithm considers combinations of two tables, starting with the smallest available combination.
- If a branch fails (i.e., remaining parties cannot be seated), the algorithm backtracks, undoing the most recent multi-table combination.
- single-table assignments are fixed — the algorithm does not try alternative single-table options if the first assignment fails. Only multi-table combinations are reconsidered during backtracking.

### Best Seating Tracking:

- If not all parties can be seated, the program may output the best partial seating (the branch that seated the most people), depending on the selected mode.

### Reservation Simulation:

- Parties are removed according to their preset reservation duration to simulate wait times for future parties.
- If a party is too large for any available table or combination, the program notifies the user and exits.

### Notes

- This algorithm does not guarantee a globally optimal solution, because of the greedy commitment to single-table seating and the limited exploration of multi-table combinations.
- However, given the constraints, the ordering heuristic, and the depth-first search, it usually produces an effective seating arrangement quickly.
- The structure reflects practical restaurant priorities: avoid splitting parties if possible, prioritize smaller tables first, and seat parties as efficiently as possible within operational constraints.

### Input File Format

1. First Line: TableSize,TableSize,TableSize,etc.
2. Subsequent Lines: PartyName,PartySize,ReservationDuration

#### Example:

```
14,3,8,1,1,2
party1,2,60
party2,1,59
party3,14,60
party4,8,60
party5,3,60
party6,1,58
```

### Usage

1. Compile source files together (main.cpp, cafe.cpp, reservation.cpp, partyImp.cpp)
2. Run the program, enter the file name, and select feature mode
3. If all features are selected, outputs best seating and wait time for next party

## Potential Improvements

- Divide parts of main.cpp into more functions for readability and testability
- Improve and increasing commenting for readability
- Make variable names more descriptive and standard
- Improve interface and output for user
- Standardize code organization and test code (originally a group project)
- Simplify class structure?
- Add GUI for creating reservations before running algorithm?
- Documentation?

