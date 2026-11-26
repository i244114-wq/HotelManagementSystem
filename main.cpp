// ============================================================================
//  main.cpp  -  console menus for the Hotel Management System
// ----------------------------------------------------------------------------
//  This file ONLY talks to the user (reads choices, prints results).
//  All the real work happens in HotelSystem, which owns the data structures.
// ============================================================================
#include <iostream>
#include <iomanip>
#include "HotelSystem.h"
#include "Benchmark.h"
#include "Utils.h"

using std::cout;
using std::string;
using namespace Utils;

static void show(const Result& r) { cout << (r.ok ? "  OK: " : "  ERROR: ") << r.message << "\n"; }

static RoomType askRoomType() {
    cout << "  Room type: 1) Single  2) Double  3) Suite\n";
    return RoomType(readInt("  Choose type: ", 1, 3) - 1);
}

// ------------------------------------------------------------------- Rooms --
static void roomsMenu(HotelSystem& h) {
    while (true) {
        printHeader("ROOMS  (Dynamic Array + Binary Search + Sorting)");
        cout << "  1. List all rooms (array order = sorted by number)\n"
                "  2. Find a room by number (binary search)\n"
                "  3. Rooms within a price range (sort + lower bound)\n"
                "  4. Sort rooms with an algorithm of your choice\n"
                "  5. Add a new room\n"
                "  6. Occupancy summary\n"
                "  0. Back\n";
        int c = readInt("  Choice: ", 0, 6);
        if (c == 0) return;
        if (c == 1) h.printRooms(h.allRooms());
        else if (c == 2) {
            int n = readInt("  Room number: ", 0, 9999);
            long long comps = 0;
            const Room* r = h.findRoom(n, &comps);
            cout << "  Binary search made " << comps << " comparison(s) over " << h.allRooms().size() << " rooms.\n";
            if (!r) cout << "  Room " << n << " does not exist.\n";
            else { DynamicArray<Room> one; one.push_back(*r); h.printRooms(one); }
        } else if (c == 3) {
            double lo = readDouble("  Minimum rate (Rs.): ", 0, 1e9);
            double hi = readDouble("  Maximum rate (Rs.): ", lo, 1e9);
            h.printRooms(h.roomsInPriceRange(lo, hi));
        } else if (c == 4) {
            cout << "  Sort by: 1) Price  2) Room number  3) Type\n";
            int key = readInt("  Key: ", 1, 3);
            cout << "  Algorithm: 1) Bubble 2) Selection 3) Insertion 4) Merge 5) Quick 6) Heap\n";
            SortAlgo algo = SortAlgo(readInt("  Algorithm: ", 1, 6));
            SortStats st;
            DynamicArray<Room> sorted = h.sortedRooms(algo, key, st);
            h.printRooms(sorted);
            cout << "  " << sortAlgoName(algo) << ": " << st.comparisons << " comparisons, " << st.moves << " moves.\n";
            if (key != 2)
                cout << "  Tip: rooms with EQUAL keys stay in number order only with a STABLE sort (Bubble, Insertion, Merge).\n";
        } else if (c == 5) {
            int n = readInt("  New room number (e.g. 105, 205, 303): ", 100, 999);
            RoomType t = askRoomType();
            double rate = readDouble("  Rate per night (Rs.): ", 1, 1e7);
            string side = readNonEmpty("  Corridor side (A = elevator side, B = stairs side): ");
            int dist = readInt("  Walking distance from the corridor (metres): ", 1, 100);
            show(h.addRoom(n, t, rate, side[0], dist));
        } else if (c == 6) h.printOccupancy();
    }
}

// ------------------------------------------------------------------ Guests --
static void guestsMenu(HotelSystem& h) {
    while (true) {
        printHeader("GUESTS  (AVL tree by ID, BST by name, linear search)");
        cout << "  1. Register a new guest\n"
                "  2. Find guest by ID (AVL tree)\n"
                "  3. Find guests by exact name (BST range)\n"
                "  4. Find guests whose name STARTS with... (BST range)\n"
                "  5. Search name/phone CONTAINING text (linear search)\n"
                "  6. List all guests by ID (AVL in-order)\n"
                "  7. List all guests alphabetically (BST in-order)\n"
                "  0. Back\n";
        int c = readInt("  Choice: ", 0, 7);
        if (c == 0) return;
        if (c == 1) {
            string name = readNonEmpty("  Full name: ");
            string phone = readLine("  Phone: ");
            show(h.registerGuest(name, phone));
        } else if (c == 2) {
            int id = readInt("  Guest ID: ", 0, 99999999);
            Guest* g = h.findGuest(id);
            DynamicArray<Guest*> list;
            if (g) list.push_back(g);
            h.printGuestTable(list);
        } else if (c == 3) h.printGuestTable(h.guestsWithExactName(readNonEmpty("  Name: ")));
        else if (c == 4) h.printGuestTable(h.guestsWithNamePrefix(readNonEmpty("  Name starts with: ")));
        else if (c == 5) h.printGuestTable(h.guestsContaining(readNonEmpty("  Text to look for: ")));
        else if (c == 6) h.printGuestTable(h.allGuestsById());
        else if (c == 7) h.printGuestTable(h.allGuestsAlphabetical());
    }
}

// -------------------------------------------------------------- Front desk --
static void frontDeskMenu(HotelSystem& h) {
    while (true) {
        printHeader("FRONT DESK  (Doubly/Singly Linked Lists, Waitlist Queue)");
        cout << "  1. Check in (any free room of a type)\n"
                "  2. Check in to a specific room\n"
                "  3. Add a charge to a guest's bill\n"
                "  4. View a guest's open bill\n"
                "  5. Check out\n"
                "  6. In-house guests (oldest first)\n"
                "  7. In-house guests (newest first)\n"
                "  8. View waitlists\n"
                "  9. Remove a guest from the waitlist\n"
                "  0. Back\n";
        int c = readInt("  Choice: ", 0, 9);
        if (c == 0) return;
        if (c == 1) {
            int id = readInt("  Guest ID: ", 0, 99999999);
            RoomType t = askRoomType();
            int nights = readInt("  Number of nights (1-30): ", 1, 30);
            show(h.checkIn(id, t, nights));
        } else if (c == 2) {
            int id = readInt("  Guest ID: ", 0, 99999999);
            int room = readInt("  Room number: ", 0, 9999);
            int nights = readInt("  Number of nights (1-30): ", 1, 30);
            show(h.checkIn(id, RoomType::SINGLE, nights, room));
        } else if (c == 3) {
            int id = readInt("  Guest ID: ", 0, 99999999);
            string what = readNonEmpty("  Description (e.g. Room service): ");
            double amt = readDouble("  Amount (Rs.): ", 0.01, 1e7);
            show(h.addCharge(id, what, amt));
        } else if (c == 4) h.printFolio(readInt("  Guest ID: ", 0, 99999999));
        else if (c == 5) {
            string invoice;
            Result r = h.checkOut(readInt("  Guest ID: ", 0, 99999999), invoice);
            if (r.ok) cout << invoice;
            show(r);
        } else if (c == 6) h.printInHouse(false);
        else if (c == 7) h.printInHouse(true);
        else if (c == 8) h.printWaitlists();
        else if (c == 9) show(h.leaveWaitlist(readInt("  Guest ID: ", 0, 99999999)));
    }
}

// ------------------------------------------------------------ Housekeeping --
static void housekeepingMenu(HotelSystem& h) {
    while (true) {
        printHeader("HOUSEKEEPING  (Circular Queue)");
        cout << "  1. View rooms waiting to be cleaned\n"
                "  2. Clean the next room (front of the queue)\n"
                "  0. Back\n";
        int c = readInt("  Choice: ", 0, 2);
        if (c == 0) return;
        if (c == 1) h.printHousekeeping();
        else show(h.cleanNextRoom());
    }
}

// ---------------------------------------------------------------- Service --
static void serviceMenu(HotelSystem& h) {
    while (true) {
        printHeader("SERVICE & MAINTENANCE REQUESTS  (Max-Heap Priority Queue)");
        cout << "  1. Log a new request\n"
                "  2. View pending requests\n"
                "  3. Serve the most urgent request\n"
                "  0. Back\n";
        int c = readInt("  Choice: ", 0, 3);
        if (c == 0) return;
        if (c == 1) {
            int room = readInt("  Room number: ", 0, 9999);
            string what = readNonEmpty("  What is needed: ");
            cout << "  Priority: 1=low (towels) 2=normal 3=important 4=urgent (AC broken) 5=emergency (leak)\n";
            int p = readInt("  Priority (1-5): ", 1, 5);
            show(h.addServiceRequest(room, what, p));
        } else if (c == 2) h.printServiceQueue();
        else show(h.serveNextRequest());
    }
}

// -------------------------------------------------------------------- Map --
static int askLocation(HotelSystem& h, const string& prompt) {
    while (true) {
        string s = readNonEmpty(prompt);
        int v = h.locationFromInput(s);
        if (v != -1) return v;
        cout << "  ! Unknown place. Type a name like 'Lobby', 'Pool', 'Corridor-2A', a room number like 204,\n"
                "    or an index from the adjacency list (Map menu option 1).\n";
    }
}

static void printRoute(Graph& g, const DynamicArray<int>& path) {
    if (path.empty()) { cout << "  No route exists (some corridors may be blocked).\n"; return; }
    cout << "  Route: " << g.pathToString(path) << "\n";
    cout << "  Steps (hallway segments): " << path.size() - 1 << "\n";
}

static void mapMenu(HotelSystem& h) {
    Graph& g = h.map();
    while (true) {
        printHeader("HOTEL MAP & NAVIGATION  (Graph: BFS, DFS, Dijkstra, MST)");
        cout << "  1. Show the map (adjacency list)\n"
                "  2. Route with FEWEST steps (BFS)\n"
                "  3. Route with SHORTEST walking distance (Dijkstra)\n"
                "  4. Guide a guest from the Lobby to their room (Dijkstra)\n"
                "  5. Nearest emergency exit from a place (Dijkstra)\n"
                "  6. BFS tour: places grouped by number of steps\n"
                "  7. DFS tour: recursive vs iterative (stack)\n"
                "  8. Block / unblock a corridor (maintenance)\n"
                "  9. Reachability check from the Lobby (DFS)\n"
                " 10. Network cabling plan (Minimum Spanning Tree: Kruskal & Prim)\n"
                "  0. Back\n";
        int c = readInt("  Choice: ", 0, 10);
        if (c == 0) return;
        if (c == 1) h.printMapAdjacency();
        else if (c == 2 || c == 3) {
            int a = askLocation(h, "  From: ");
            int b = askLocation(h, "  To: ");
            if (c == 2) {
                DynamicArray<int> p = g.bfsPath(a, b);
                printRoute(g, p);
                if (!p.empty()) {
                    int metres = 0;
                    for (int i = 0; i + 1 < p.size(); i++)
                        g.neighbours(p[i]).forEach([&](const Edge& e) { if (e.to == p[i + 1]) metres += e.weight; });
                    cout << "  Walking distance of this route: " << metres << " m (BFS ignores distances!)\n";
                }
            } else {
                int d = 0;
                DynamicArray<int> p = g.shortestPath(a, b, d);
                printRoute(g, p);
                if (!p.empty()) cout << "  Total walking distance: " << d << " m\n";
            }
        } else if (c == 4) {
            int id = readInt("  Guest ID: ", 0, 99999999);
            Guest* gu = h.findGuest(id);
            if (!gu) cout << "  No such guest.\n";
            else if (!gu->inHouse) cout << "  " << gu->name << " has no room right now.\n";
            else {
                int d = 0;
                DynamicArray<int> p = g.shortestPath(g.findLocation("Lobby"), g.findLocation("Room " + std::to_string(gu->roomNumber)), d);
                cout << "  Directions for " << gu->name << ":\n";
                printRoute(g, p);
                if (!p.empty()) cout << "  Total walking distance: " << d << " m\n";
            }
        } else if (c == 5) {
            int a = askLocation(h, "  You are at: ");
            DynamicArray<int> p; int d = 0;
            int ex = g.nearestExit(a, p, d);
            if (ex == -1) cout << "  !!! No exit is reachable. Corridors are blocked - alert security!\n";
            else { cout << "  Nearest exit: " << g.nameOf(ex) << " (" << d << " m)\n"; printRoute(g, p); }
        } else if (c == 6) {
            int a = askLocation(h, "  Start from: ");
            DynamicArray<int> level;
            DynamicArray<int> order = g.bfsOrder(a, &level);
            int maxLevel = 0;
            for (int i = 0; i < order.size(); i++) if (level[order[i]] > maxLevel) maxLevel = level[order[i]];
            for (int L = 0; L <= maxLevel; L++) {
                cout << "  " << L << " step(s): ";
                bool first = true;
                for (int i = 0; i < order.size(); i++)
                    if (level[order[i]] == L) { cout << (first ? "" : ", ") << g.nameOf(order[i]); first = false; }
                cout << "\n";
            }
        } else if (c == 7) {
            int a = askLocation(h, "  Start from: ");
            cout << "  Recursive DFS : " << g.pathToString(g.dfsRecursiveOrder(a)) << "\n";
            cout << "  Iterative DFS : " << g.pathToString(g.dfsIterativeOrder(a)) << "\n";
            cout << "  (Same order: the explicit Stack does the job of the recursion call stack.)\n";
        } else if (c == 8) {
            int a = askLocation(h, "  Corridor end 1: ");
            int b = askLocation(h, "  Corridor end 2: ");
            bool block = readYesNo("  Block it? (n = reopen)");
            if (g.setBlocked(a, b, block))
                cout << "  Walkway " << g.nameOf(a) << " <-> " << g.nameOf(b) << (block ? " BLOCKED." : " reopened.") << "\n";
            else cout << "  ERROR: there is no direct walkway between those two places.\n";
        } else if (c == 9) {
            DynamicArray<int> missing = g.unreachableFrom(g.findLocation("Lobby"));
            if (missing.empty()) cout << "  All " << g.vertexCount() << " places are reachable from the Lobby.\n";
            else {
                cout << "  WARNING: " << missing.size() << " place(s) cannot be reached from the Lobby:\n";
                for (int i = 0; i < missing.size(); i++) cout << "   - " << g.nameOf(missing[i]) << "\n";
            }
        } else if (c == 10) {
            DynamicArray<WeightedEdge> k, p;
            int kt = g.kruskalMST(k);
            int pt = g.primMST(p);
            cout << "  Kruskal's MST (" << k.size() << " cables):\n";
            for (int i = 0; i < k.size(); i++)
                cout << "   " << Utils::padRight(g.nameOf(k[i].u) + " <-> " + g.nameOf(k[i].v), 34) << k[i].w << " m\n";
            cout << "  Kruskal total cable : " << kt << " m\n";
            cout << "  Prim's total cable  : " << pt << " m  (" << p.size() << " cables)\n";
            int all = 0;
            for (int u = 0; u < g.vertexCount(); u++) g.neighbours(u).forEach([&](const Edge& e) { if (u < e.to) all += e.weight; });
            cout << "  Cabling EVERY corridor would need " << all << " m -> MST saves " << (all - kt) << " m.\n";
            cout << "  (A spanning tree of V places always has exactly V-1 = " << g.vertexCount() - 1 << " cables.)\n";
        }
    }
}

// ---------------------------------------------------------------- Reports --
static void reportsMenu(HotelSystem& h) {
    while (true) {
        printHeader("REPORTS  (Recursion + Stable Merge Sort)");
        cout << "  1. Occupancy summary\n"
                "  2. Revenue & completed stays (recursive total)\n"
                "  3. Top spending guests (merge sort, stable)\n"
                "  0. Back\n";
        int c = readInt("  Choice: ", 0, 3);
        if (c == 0) return;
        if (c == 1) h.printOccupancy();
        else if (c == 2) {
            const DynamicArray<Transaction>& t = h.allTransactions();
            if (t.empty()) cout << "  No completed stays yet.\n";
            for (int i = 0; i < t.size(); i++)
                cout << "   " << Utils::padRight(t[i].guestName + " (ID " + std::to_string(t[i].guestId) + ")", 28)
                     << "Room " << t[i].roomNumber << ", " << t[i].nights << " night(s)   " << Utils::money(t[i].amount) << "\n";
            cout << "  Total revenue (divide & conquer recursion): " << Utils::money(h.totalRevenueRecursive()) << "\n";
        } else if (c == 3) {
            DynamicArray<Guest*> top = h.topSpenders();
            h.printGuestTable(top);
        }
    }
}

// ------------------------------------------------------------- Benchmarks --
static void benchmarkMenu() {
    while (true) {
        printHeader("EFFICIENCY BENCHMARKS");
        cout << "  1. Sorting race - quick (sizes up to 5,000)\n"
                "  2. Sorting race - full  (sizes up to 20,000, takes ~10-20 seconds)\n"
                "  3. Search race  (linear vs binary)\n"
                "  4. Tree race    (BST vs AVL)\n"
                "  0. Back\n";
        int c = readInt("  Choice: ", 0, 4);
        if (c == 0) return;
        if (c == 1) Benchmark::sortingRace(5000);
        else if (c == 2) Benchmark::sortingRace(20000);
        else if (c == 3) Benchmark::searchRace();
        else Benchmark::treeRace();
    }
}

// -------------------------------------------------------------- Inspector --
static void inspectorMenu(HotelSystem& h) {
    while (true) {
        printHeader("DATA STRUCTURE INSPECTOR  (see inside every structure)");
        cout << "  1. Dynamic array  - room inventory in memory\n"
                "  2. AVL tree       - guest ID index (+ rotation demo)\n"
                "  3. BST            - guest name directory\n"
                "  4. Heap           - service requests\n"
                "  5. Stack          - undo history\n"
                "  6. Queues         - waitlists (linked) + housekeeping (circular)\n"
                "  7. Doubly linked  - in-house register both directions\n"
                "  8. Graph          - adjacency list\n"
                "  0. Back\n";
        int c = readInt("  Choice: ", 0, 8);
        if (c == 0) return;
        switch (c) {
            case 1: h.inspectDynamicArray(); break;
            case 2: h.inspectAVL(readYesNo("  Also run the rotation demo?")); break;
            case 3: h.inspectBST(); break;
            case 4: h.inspectHeap(); break;
            case 5: h.printUndoStack(); break;
            case 6: h.printWaitlists(); h.printHousekeeping(); break;
            case 7: h.printInHouse(false); h.printInHouse(true); break;
            case 8: h.printMapAdjacency(); break;
        }
    }
}

// -------------------------------------------------------------------- main --
int main() {
    HotelSystem hotel;
    hotel.seedDemoData();

    cout << "\n  ************************************************************\n"
            "  *        GRAND DS HOTEL - Hotel Management System          *\n"
            "  *   CS2003 Data Structures Capstone  (C++, console app)    *\n"
            "  ************************************************************\n"
            "  Demo data loaded: 10 rooms, 8 guests, 6 in-house, 1 on the waitlist,\n"
            "  1 room waiting for housekeeping, 4 service requests.\n";

    while (true) {
        printHeader("MAIN MENU");
        cout << "   1. Rooms\n"
                "   2. Guests\n"
                "   3. Front desk (check-in / check-out / bills / waitlist)\n"
                "   4. Housekeeping\n"
                "   5. Service & maintenance requests\n"
                "   6. Hotel map & navigation\n"
                "   7. Undo last action   (" << hotel.undoCount() << " available)\n"
                "   8. Reports\n"
                "   9. Efficiency benchmarks\n"
                "  10. Data structure inspector\n"
                "   0. Exit\n";
        int c = readInt("  Choice: ", 0, 10);
        switch (c) {
            case 0: cout << "  Goodbye!\n"; return 0;
            case 1: roomsMenu(hotel); break;
            case 2: guestsMenu(hotel); break;
            case 3: frontDeskMenu(hotel); break;
            case 4: housekeepingMenu(hotel); break;
            case 5: serviceMenu(hotel); break;
            case 6: mapMenu(hotel); break;
            case 7: show(hotel.undo()); break;
            case 8: reportsMenu(hotel); break;
            case 9: benchmarkMenu(); break;
            case 10: inspectorMenu(hotel); break;
        }
    }
}
