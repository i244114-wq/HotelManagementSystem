# Grand DS Hotel - Hotel Management System

**CS2003: Data Structures & Business Applications - Capstone Project**

A hotel management program that runs in the terminal (console). It handles rooms, guests, check-in and check-out, bills, a waitlist, housekeeping, service requests and a map of the hotel. Behind each feature is a data structure we built ourselves in C++.

> How to run it: see **[HOW_TO_RUN.md](HOW_TO_RUN.md)**.

---

## Group members

| Name | Roll number | Part of the project |
| --- | --- | --- |
| Sarah Tariq | 24i-4114| Module 1 - Lists, stack, queues |
| Ayesha Khan | 24i-5132| Module 2 - Trees and heap |
| Hafsa Khan | 24i-5038| Module 3 - Hotel map (graphs) |
| Emaan Hafeez| 24i-5052 | Module 4 - Searching, sorting, recursion, speed tests |

---

## Features

| Menu | What it does |
| --- | --- |
| 1. Rooms | List rooms, find a room, rooms in a price range, sort rooms, add a room |
| 2. Guests | Register guests, find a guest by ID or name, search by part of a name or phone number |
| 3. Front desk | Check in, check out with an invoice, add charges to a bill, see who is staying, see the waitlist |
| 4. Housekeeping | See which rooms need cleaning, clean the next one (it goes to the next waiting guest automatically) |
| 5. Service requests | Log requests with an urgency level; the most urgent is handled first |
| 6. Hotel map | Directions to a room, nearest emergency exit, closed-corridor check, cheapest network cabling plan |
| 7. Undo | Undo the last registration, check-in or charge |
| 8. Reports | Occupancy, total revenue, top-spending guests |
| 9. Benchmarks | Speed tests that compare the algorithms |
| 10. Inspector | Shows what is inside each data structure |

---

## Which data structure does what

| Module | Data structure | Used for |
| --- | --- | --- |
| 1 | Dynamic array | The list of rooms |
| 1 | Singly linked list | Each guest's bill |
| 1 | Doubly linked list | Guests currently staying |
| 1 | Stack | Undo |
| 1 | Queue | Waitlist and housekeeping line |
| 2 | Binary search tree (BST) | Guest names, alphabetical list |
| 2 | AVL tree (balanced tree) | Guests by ID number |
| 2 | Heap / priority queue | Service requests (most urgent first) |
| 3 | Graph + BFS / DFS | Hotel map, fewest-steps route, reachability |
| 3 | Dijkstra | Shortest walking route, nearest exit |
| 3 | Kruskal and Prim (MST) | Cheapest network cabling |
| 4 | Linear and binary search | Finding rooms and guests |
| 4 | 6 sorting algorithms | Sorting rooms, reports, speed tests |
| 4 | Recursion | Trees, sorting, bill totals |

---

## How the program is organised

```
   main.cpp         ->  the menus (what you see and type)
       |
   HotelSystem      ->  the hotel rules (check-in, waitlist, undo...)
       |
   include/ files   ->  the data structures (array, list, stack, tree...)
```

```
HotelManagementSystem/
|-- include/            the data structures
|-- src/                main.cpp (menus) and the hotel logic
|-- build_and_run.bat   Windows: double-click to start
|-- build_and_run.sh    Mac / Linux / WSL: start with  sh build_and_run.sh
|-- README.md           this page
|-- HOW_TO_RUN.md       step-by-step guide
```

---

