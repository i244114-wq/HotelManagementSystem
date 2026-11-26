// ============================================================================
//  HotelSystem.h  -  the "brain" of the hotel. Owns every data structure.
// ----------------------------------------------------------------------------
//  FEATURE                         DATA STRUCTURE              WHY (short)
//  ------------------------------  --------------------------  ---------------------------------
//  Room inventory                  DynamicArray (sorted)       O(1) index, binary search by number
//  Find room by number             Binary search               O(log n) on sorted array
//  Rooms in a price range          Merge sort + lower bound    sort a copy once, jump to range
//  Guest master index (by ID)      AVL tree                    IDs are sequential -> BST would degrade
//  Guest name directory            BST (name, id)              alphabetical in-order + prefix range
//  "Name/phone contains ..."       Linear search               substring has no order to exploit
//  In-house guest register         Doubly linked list          O(1) check-out removal via node ptr
//  Guest bill (folio)              Singly linked list          append-only, read front-to-back
//  Bill total                      Recursion                   total = this + total(rest)
//  Room waitlist (per type)        LinkedQueue (FIFO)          fairness; unknown size
//  Housekeeping                    CircularQueue (FIFO)        bounded by #rooms; fixed array
//  Service / maintenance requests  Max-heap priority queue     most urgent first, O(log n)
//  Undo                            Stack (LIFO)                most recent action reversed first
//  Hotel map & navigation          Graph (adjacency list)      sparse building
//  Fewest-steps route              BFS                         unweighted shortest path
//  Reachability after closures     DFS                         visit everything reachable
//  Shortest walk / nearest exit    Dijkstra (with min-heap)    non-negative weights
//  Network cabling plan            Kruskal + Prim MST          connect all at minimum cost
//  Top spenders report             Merge sort (stable)         ties keep ID order
// ============================================================================
#ifndef HOTEL_SYSTEM_H
#define HOTEL_SYSTEM_H

#include <string>
#include "DynamicArray.h"
#include "SinglyLinkedList.h"
#include "DoublyLinkedList.h"
#include "Stack.h"
#include "Queue.h"
#include "BST.h"
#include "AVLTree.h"
#include "Heap.h"
#include "Graph.h"
#include "Sorting.h"
#include "Models.h"

enum class SortAlgo { BUBBLE = 1, SELECTION, INSERTION, MERGE, QUICK, HEAP };
std::string sortAlgoName(SortAlgo a);

class HotelSystem {
private:
    // ---------------- Module 1: linear ----------------
    DynamicArray<Room>          rooms;                       // always sorted by room number
    DoublyLinkedList<int>       inHouse;                     // guest IDs currently staying
    LinkedQueue<WaitEntry>      waitlist[NUM_ROOM_TYPES];    // one FIFO line per room type
    CircularQueue<int>          housekeeping;                // room numbers waiting to be cleaned
    Stack<UndoAction>           undoStack;

    // ---------------- Module 2: hierarchical ----------
    AVLTree<int, Guest*>        guestsById;                  // OWNS the Guest objects
    BST<NameKey, Guest*>        guestsByName;                // secondary index (same pointers)
    Heap<ServiceRequest, MoreUrgent> serviceQueue;

    // ---------------- Module 3: graph -----------------
    Graph                       hotelMap;

    // ---------------- records -------------------------
    DynamicArray<Transaction>   transactions;
    int nextGuestId   = 1001;
    int nextChargeId  = 1;
    int nextRequestSeq = 1;
    int nextWaitTicket = 1;

    // helpers
    int    roomIndex(int number, long long* comparisons = nullptr) const;   // binary search
    Room*  roomPtr(int number);
    void   occupyRoom(Room& room, Guest& g, int nights);
    std::string assignFromWaitlist(Room& room);
    void   buildMapSkeleton();
    double recursiveSum(int lo, int hi) const;                // divide & conquer revenue total

public:
    HotelSystem();
    ~HotelSystem();
    HotelSystem(const HotelSystem&) = delete;
    HotelSystem& operator=(const HotelSystem&) = delete;

    void seedDemoData();

    // ---------- rooms ----------
    Result addRoom(int number, RoomType type, double rate, char corridorSide, int distance);
    const Room* findRoom(int number, long long* comparisons = nullptr) const;
    DynamicArray<Room> roomsInPriceRange(double lo, double hi) const;
    DynamicArray<Room> sortedRooms(SortAlgo algo, int sortKey, SortStats& stats) const; // key 1=price 2=number 3=type
    const DynamicArray<Room>& allRooms() const { return rooms; }

    // ---------- guests ----------
    Result registerGuest(const std::string& name, const std::string& phone, int* newId = nullptr);
    Guest* findGuest(int id);
    DynamicArray<Guest*> guestsWithExactName(const std::string& name) const;
    DynamicArray<Guest*> guestsWithNamePrefix(const std::string& prefix) const;
    DynamicArray<Guest*> guestsContaining(const std::string& text) const;   // linear search
    DynamicArray<Guest*> allGuestsById() const;
    DynamicArray<Guest*> allGuestsAlphabetical() const;

    // ---------- front desk ----------
    Result checkIn(int guestId, RoomType type, int nights, int specificRoom = -1, bool recordUndo = true);
    Result addCharge(int guestId, const std::string& description, double amount, bool recordUndo = true);
    Result checkOut(int guestId, std::string& invoice);
    Result leaveWaitlist(int guestId);
    double folioTotal(int guestId);                      // recursive

    // ---------- housekeeping ----------
    Result cleanNextRoom();

    // ---------- service requests ----------
    Result addServiceRequest(int roomNumber, const std::string& description, int priority);
    Result serveNextRequest();

    // ---------- undo ----------
    Result undo();
    int    undoCount() const { return undoStack.size(); }
    void   clearUndo() { undoStack.clear(); }

    // ---------- reports ----------
    double totalRevenueRecursive() const;
    DynamicArray<Guest*> topSpenders() const;            // merge sort, stable
    const DynamicArray<Transaction>& allTransactions() const { return transactions; }

    // ---------- map ----------
    Graph& map() { return hotelMap; }
    int    locationFromInput(const std::string& text) const;    // "Lobby", "204", "Room 204", or index

    // ---------- printing (used by menus & the Inspector) ----------
    void printRooms(const DynamicArray<Room>& list) const;
    void printGuestTable(const DynamicArray<Guest*>& list) const;
    void printInHouse(bool newestFirst) const;
    void printFolio(int guestId);
    void printWaitlists() const;
    void printHousekeeping() const;
    void printServiceQueue() const;
    void printUndoStack() const;
    void printOccupancy() const;
    void printMapAdjacency() const;

    void inspectDynamicArray() const;
    void inspectAVL(bool traceDemo);
    void inspectBST() const;
    void inspectHeap() const;
};

#endif
