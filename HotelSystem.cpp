// ============================================================================
//  HotelSystem.cpp  -  hotel business logic, built on our data structures
// ============================================================================
#include "HotelSystem.h"
#include "Searching.h"
#include "Utils.h"
#include <iostream>
#include <iomanip>
#include <climits>

using std::cout;
using std::string;

std::string sortAlgoName(SortAlgo a) {
    switch (a) {
        case SortAlgo::BUBBLE:    return "Bubble Sort";
        case SortAlgo::SELECTION: return "Selection Sort";
        case SortAlgo::INSERTION: return "Insertion Sort";
        case SortAlgo::MERGE:     return "Merge Sort";
        case SortAlgo::QUICK:     return "Quick Sort";
        default:                  return "Heap Sort";
    }
}

static int roomNumberOf(const Room& r) { return r.number; }

// ============================================================================
//  Construction / destruction
// ============================================================================
HotelSystem::HotelSystem() : housekeeping(16) {
    buildMapSkeleton();
}

HotelSystem::~HotelSystem() {
    // The AVL tree "owns" the Guest objects; the BST only shares the pointers.
    guestsById.inorder([](const int&, Guest* const& g) { delete g; });
}

// The building WITHOUT rooms. Rooms are attached by addRoom().
//   Ground floor : Lobby, Reception, Restaurant, Pool, Gym, 2 exits,
//                  Elevator-G, Stairs-G
//   Floors 1..3  : Elevator-n, Stairs-n, Corridor-nA (elevator side),
//                  Corridor-nB (stairs side)
void HotelSystem::buildMapSkeleton() {
    Graph& g = hotelMap;
    int lobby      = g.addLocation("Lobby");
    int reception  = g.addLocation("Reception");
    int restaurant = g.addLocation("Restaurant");
    int pool       = g.addLocation("Pool");
    int gym        = g.addLocation("Gym");
    int mainExit   = g.addLocation("Main Exit", true);
    int eastExit   = g.addLocation("East Exit", true);
    int elevG      = g.addLocation("Elevator-G");
    int stairsG    = g.addLocation("Stairs-G");

    g.addEdge(lobby, reception, 5);
    g.addEdge(lobby, mainExit, 10);
    g.addEdge(lobby, restaurant, 20);
    g.addEdge(lobby, elevG, 15);
    g.addEdge(lobby, stairsG, 12);
    g.addEdge(restaurant, pool, 40);
    g.addEdge(restaurant, eastExit, 30);
    g.addEdge(pool, gym, 10);
    g.addEdge(gym, eastExit, 8);
    g.addEdge(stairsG, eastExit, 18);

    int prevElev = elevG, prevStairs = stairsG;
    for (int f = 1; f <= 3; f++) {
        string n = std::to_string(f);
        int elev   = g.addLocation("Elevator-" + n);
        int stairs = g.addLocation("Stairs-" + n);
        int corrA  = g.addLocation("Corridor-" + n + "A");
        int corrB  = g.addLocation("Corridor-" + n + "B");
        g.addEdge(prevElev, elev, 4);       // elevator ride between floors
        g.addEdge(prevStairs, stairs, 10);  // one flight of stairs
        g.addEdge(elev, corrA, 5);
        g.addEdge(stairs, corrB, 5);
        g.addEdge(corrA, corrB, 15);
        prevElev = elev; prevStairs = stairs;
    }
}

void HotelSystem::seedDemoData() {
    // ---- rooms: number, type, rate, corridor side, distance from corridor ----
    addRoom(101, RoomType::SINGLE, 6500, 'A', 3);
    addRoom(102, RoomType::SINGLE, 6500, 'A', 6);
    addRoom(103, RoomType::DOUBLE, 9500, 'B', 3);
    addRoom(104, RoomType::DOUBLE, 9500, 'B', 6);
    addRoom(201, RoomType::SINGLE, 6500, 'A', 3);
    addRoom(202, RoomType::DOUBLE, 9500, 'A', 6);
    addRoom(203, RoomType::DOUBLE, 9500, 'B', 3);
    addRoom(204, RoomType::DOUBLE, 9500, 'B', 6);
    addRoom(301, RoomType::SUITE, 18000, 'A', 4);
    addRoom(302, RoomType::SUITE, 18000, 'B', 4);

    // ---- guests (IDs are handed out in order: 1001, 1002, ...) ----
    registerGuest("Ahmed Raza",      "0300-1112233");   // 1001
    registerGuest("Fatima Noor",     "0321-4445566");   // 1002
    registerGuest("Ali Khan",        "0333-7778899");   // 1003
    registerGuest("Ayesha Siddiqui", "0345-1212121");   // 1004
    registerGuest("Bilal Ahmed",     "0301-3434343");   // 1005
    registerGuest("Zainab Hussain",  "0312-5656565");   // 1006
    registerGuest("Ali Khan",        "0302-9090909");   // 1007 (same name as 1003!)
    registerGuest("Hamza Malik",     "0315-2323232");   // 1008

    checkIn(1001, RoomType::DOUBLE, 3);   // -> 103
    checkIn(1002, RoomType::SUITE, 2);    // -> 301
    checkIn(1003, RoomType::SINGLE, 1);   // -> 101
    checkIn(1004, RoomType::DOUBLE, 4);   // -> 104
    checkIn(1005, RoomType::SINGLE, 2);   // -> 102
    addCharge(1005, "Laundry", 800);
    string invoice;
    checkOut(1005, invoice);              // 102 -> housekeeping queue
    checkIn(1006, RoomType::SINGLE, 3);   // -> 201
    checkIn(1007, RoomType::SINGLE, 2);   // no single free -> WAITLIST
    checkIn(1008, RoomType::SUITE, 1);    // -> 302

    addCharge(1001, "Room service - dinner", 1200);
    addCharge(1001, "Minibar", 650);
    addCharge(1002, "Spa treatment", 3500);

    addServiceRequest(103, "Extra towels", 1);
    addServiceRequest(301, "AC not cooling", 4);
    addServiceRequest(104, "Water leak in bathroom", 5);
    addServiceRequest(101, "Late checkout request", 2);

    undoStack.clear();                    // demo data is not "undoable"
}

// ============================================================================
//  Rooms
// ============================================================================
int HotelSystem::roomIndex(int number, long long* comparisons) const {
    return Searching::binarySearch(rooms, number, roomNumberOf, comparisons);
}

Room* HotelSystem::roomPtr(int number) {
    int idx = roomIndex(number);
    return idx == -1 ? nullptr : &rooms[idx];
}

const Room* HotelSystem::findRoom(int number, long long* comparisons) const {
    int idx = roomIndex(number, comparisons);
    return idx == -1 ? nullptr : &rooms[idx];
}

Result HotelSystem::addRoom(int number, RoomType type, double rate, char side, int distance) {
    if (number < 100 || number > 999) return {false, "Room numbers must have 3 digits (100-999)."};
    int floor = number / 100;
    if (side == 'a') side = 'A';
    if (side == 'b') side = 'B';
    if (side != 'A' && side != 'B') return {false, "Corridor side must be A or B."};
    int corridor = hotelMap.findLocation("Corridor-" + std::to_string(floor) + side);
    if (corridor == -1) return {false, "The building map has no floor " + std::to_string(floor) + " (floors 1-3 exist)."};
    if (roomIndex(number) != -1) return {false, "Room " + std::to_string(number) + " already exists."};
    if (rate <= 0) return {false, "Rate must be positive."};
    if (distance <= 0) return {false, "Distance must be positive."};

    Room r;
    r.number = number; r.floor = floor; r.type = type; r.rate = rate;

    // Keep the array SORTED so binary search stays valid:
    // find the first room with a bigger number and insert in front of it.
    int pos = Searching::lowerBound(rooms, number, roomNumberOf);
    rooms.insertAt(pos, r);

    int node = hotelMap.addLocation("Room " + std::to_string(number));
    hotelMap.addEdge(node, corridor, distance);

    // The housekeeping circular queue must be able to hold every room once.
    if (rooms.size() > housekeeping.capacity()) housekeeping.resize(housekeeping.capacity() * 2);

    string msg = "Room " + std::to_string(number) + " (" + roomTypeName(type) + ") added at array index "
               + std::to_string(pos) + " and connected to Corridor-" + std::to_string(floor) + side + ".";
    string extra = assignFromWaitlist(*roomPtr(number));
    if (!extra.empty()) msg += "\n  " + extra;
    return {true, msg};
}

// Sort a COPY by price (merge sort), then jump to the first room >= lo with
// lower bound and walk forward while the price is <= hi.
DynamicArray<Room> HotelSystem::roomsInPriceRange(double lo, double hi) const {
    DynamicArray<Room> byPrice(rooms);
    Sorting::mergeSort(byPrice, [](const Room& a, const Room& b) { return a.rate < b.rate; });
    int start = Searching::lowerBound(byPrice, lo, [](const Room& r) { return r.rate; });
    DynamicArray<Room> out;
    for (int i = start; i < byPrice.size() && byPrice[i].rate <= hi; i++) out.push_back(byPrice[i]);
    return out;
}

DynamicArray<Room> HotelSystem::sortedRooms(SortAlgo algo, int sortKey, SortStats& st) const {
    DynamicArray<Room> copy(rooms);       // never disturb the master (number-sorted) array
    // NOTE: price / type keys deliberately have NO tie-breaker, so you can SEE
    // stability: stable algorithms keep equal-priced rooms in room-number order.
    auto byPrice  = [](const Room& a, const Room& b) { return a.rate < b.rate; };
    auto byNumber = [](const Room& a, const Room& b) { return a.number < b.number; };
    auto byType   = [](const Room& a, const Room& b) { return int(a.type) < int(b.type); };

    auto run = [&](auto less) {
        switch (algo) {
            case SortAlgo::BUBBLE:    Sorting::bubbleSort(copy, less, st); break;
            case SortAlgo::SELECTION: Sorting::selectionSort(copy, less, st); break;
            case SortAlgo::INSERTION: Sorting::insertionSort(copy, less, st); break;
            case SortAlgo::MERGE:     Sorting::mergeSort(copy, less, st); break;
            case SortAlgo::QUICK:     Sorting::quickSort(copy, less, st); break;
            case SortAlgo::HEAP:      Sorting::heapSort(copy, less, st); break;
        }
    };
    if (sortKey == 1) run(byPrice);
    else if (sortKey == 2) run(byNumber);
    else run(byType);
    return copy;
}

// ============================================================================
//  Guests
// ============================================================================
Result HotelSystem::registerGuest(const string& name, const string& phone, int* newId) {
    string cleanName = Utils::trim(name);
    if (cleanName.empty()) return {false, "Name cannot be empty."};
    Guest* g = new Guest();
    g->id = nextGuestId++;
    g->name = cleanName;
    g->phone = Utils::trim(phone);

    guestsById.insert(g->id, g);                                     // AVL  (by ID)
    guestsByName.insert(NameKey{Utils::toLower(cleanName), g->id}, g); // BST (by name)

    UndoAction a; a.type = UndoAction::REGISTER_GUEST; a.guestId = g->id;
    a.label = "Register guest " + std::to_string(g->id) + " (" + g->name + ")";
    undoStack.push(a);

    if (newId) *newId = g->id;
    return {true, "Guest registered with ID " + std::to_string(g->id) + "."};
}

Guest* HotelSystem::findGuest(int id) {
    Guest** p = guestsById.find(id);       // AVL search: O(log n) guaranteed
    return p ? *p : nullptr;
}

DynamicArray<Guest*> HotelSystem::guestsWithExactName(const string& name) const {
    DynamicArray<Guest*> out;
    string key = Utils::toLower(Utils::trim(name));
    // All keys (key, any id) lie between (key, INT_MIN) and (key, INT_MAX).
    guestsByName.rangeVisit(NameKey{key, INT_MIN}, NameKey{key, INT_MAX},
                            [&](const NameKey&, Guest* const& g) { out.push_back(g); });
    return out;
}

DynamicArray<Guest*> HotelSystem::guestsWithNamePrefix(const string& prefix) const {
    DynamicArray<Guest*> out;
    string p = Utils::toLower(Utils::trim(prefix));
    // Every name starting with p is >= p and < p + (a character bigger than any letter).
    guestsByName.rangeVisit(NameKey{p, INT_MIN}, NameKey{p + char(0x7f), INT_MAX},
                            [&](const NameKey&, Guest* const& g) { out.push_back(g); });
    return out;
}

DynamicArray<Guest*> HotelSystem::allGuestsById() const {
    DynamicArray<Guest*> out;
    guestsById.inorder([&](const int&, Guest* const& g) { out.push_back(g); });
    return out;
}

DynamicArray<Guest*> HotelSystem::allGuestsAlphabetical() const {
    DynamicArray<Guest*> out;
    guestsByName.inorder([&](const NameKey&, Guest* const& g) { out.push_back(g); });
    return out;
}

// "Contains" has no order to exploit -> LINEAR search over every guest.
DynamicArray<Guest*> HotelSystem::guestsContaining(const string& text) const {
    DynamicArray<Guest*> all = allGuestsById();
    DynamicArray<int> hits = Searching::linearSearchAll(all, [&](Guest* g) {
        return Utils::containsIgnoreCase(g->name, text) || g->phone.find(text) != string::npos;
    });
    DynamicArray<Guest*> out;
    for (int i = 0; i < hits.size(); i++) out.push_back(all[hits[i]]);
    return out;
}

// ============================================================================
//  Front desk
// ============================================================================
void HotelSystem::occupyRoom(Room& room, Guest& g, int nights) {
    room.status  = RoomStatus::OCCUPIED;
    room.guestId = g.id;
    g.inHouse    = true;
    g.roomNumber = room.number;
    g.nights     = nights;
    g.stayId++;
    g.waiting    = false;
    g.registerNode = inHouse.pushBack(g.id);   // O(1); remember the node for O(1) checkout
}

Result HotelSystem::checkIn(int guestId, RoomType type, int nights, int specificRoom, bool recordUndo) {
    Guest* g = findGuest(guestId);
    if (!g) return {false, "No guest with ID " + std::to_string(guestId) + "."};
    if (g->inHouse) return {false, g->name + " is already staying in room " + std::to_string(g->roomNumber) + "."};
    if (g->waiting) return {false, g->name + " is already on the " + roomTypeName(g->waitingFor) + " waitlist."};
    if (nights < 1) return {false, "Nights must be at least 1."};

    Room* room = nullptr;
    if (specificRoom != -1) {
        room = roomPtr(specificRoom);                            // binary search
        if (!room) return {false, "Room " + std::to_string(specificRoom) + " does not exist."};
        if (room->status != RoomStatus::AVAILABLE)
            return {false, "Room " + std::to_string(specificRoom) + " is " + roomStatusName(room->status) + "."};
    } else {
        // LINEAR search: first available room of the requested type (lowest number).
        int idx = Searching::linearSearch(rooms, [&](const Room& r) {
            return r.type == type && r.status == RoomStatus::AVAILABLE;
        });
        if (idx == -1) {
            // Hotel full for this type -> join the FIFO waitlist.
            WaitEntry e; e.guestId = guestId; e.nights = nights; e.ticket = nextWaitTicket++;
            waitlist[int(type)].enqueue(e);
            g->waiting = true; g->waitingFor = type; g->waitTicket = e.ticket;
            return {true, "No " + roomTypeName(type) + " room is free. " + g->name +
                          " joined the waitlist (people waiting: " + std::to_string(waitlist[int(type)].size()) + ")."};
        }
        room = &rooms[idx];
    }

    occupyRoom(*room, *g, nights);
    if (recordUndo) {
        UndoAction a; a.type = UndoAction::CHECK_IN; a.guestId = guestId;
        a.roomNumber = room->number; a.stayId = g->stayId;
        a.label = "Check-in of " + g->name + " to room " + std::to_string(room->number);
        undoStack.push(a);
    }
    return {true, g->name + " checked into room " + std::to_string(room->number) + " (" +
                  roomTypeName(room->type) + ", " + std::to_string(nights) + " night(s))."};
}

Result HotelSystem::addCharge(int guestId, const string& description, double amount, bool recordUndo) {
    Guest* g = findGuest(guestId);
    if (!g) return {false, "No guest with ID " + std::to_string(guestId) + "."};
    if (!g->inHouse) return {false, g->name + " is not staying at the hotel right now."};
    if (amount <= 0) return {false, "Amount must be positive."};
    Charge c; c.id = nextChargeId++; c.description = description; c.amount = amount;
    g->folio.pushBack(c);                                        // O(1) append (tail pointer)
    if (recordUndo) {
        UndoAction a; a.type = UndoAction::ADD_CHARGE; a.guestId = guestId;
        a.stayId = g->stayId; a.chargeId = c.id;
        a.label = "Charge '" + description + "' " + Utils::money(amount) + " for " + g->name;
        undoStack.push(a);
    }
    return {true, "Added " + Utils::money(amount) + " (" + description + ") to " + g->name + "'s bill."};
}

double HotelSystem::folioTotal(int guestId) {
    Guest* g = findGuest(guestId);
    if (!g) return 0.0;
    return g->folio.sumRecursive([](const Charge& c) { return c.amount; });   // RECURSION
}

Result HotelSystem::checkOut(int guestId, string& invoice) {
    Guest* g = findGuest(guestId);
    if (!g) return {false, "No guest with ID " + std::to_string(guestId) + "."};
    if (!g->inHouse) return {false, g->name + " is not checked in."};
    Room* room = roomPtr(g->roomNumber);

    // 1) Post the room charge, then total the bill recursively.
    Charge rc; rc.id = nextChargeId++;
    rc.description = "Room " + std::to_string(room->number) + ": " + std::to_string(g->nights) +
                     " night(s) x " + Utils::money(room->rate);
    rc.amount = g->nights * room->rate;
    g->folio.pushBack(rc);
    double total = g->folio.sumRecursive([](const Charge& c) { return c.amount; });

    // 2) Build the invoice text.
    invoice  = "  ---------------- INVOICE ----------------\n";
    invoice += "  Guest : " + g->name + " (ID " + std::to_string(g->id) + ")\n";
    invoice += "  Room  : " + std::to_string(room->number) + " (" + roomTypeName(room->type) + ")\n";
    g->folio.forEach([&](const Charge& c) {
        invoice += "   - " + Utils::padRight(c.description, 38) + Utils::money(c.amount) + "\n";
    });
    invoice += "  TOTAL : " + Utils::money(total) + "\n";
    invoice += "  ------------------------------------------\n";

    // 3) Record the payment.
    Transaction t; t.guestId = g->id; t.guestName = g->name; t.roomNumber = room->number;
    t.nights = g->nights; t.amount = total;
    transactions.push_back(t);
    g->totalSpent += total;
    g->visits++;

    // 4) Free the guest: O(1) unlink from the in-house doubly linked list.
    g->folio.clear();
    inHouse.remove(g->registerNode);
    g->registerNode = nullptr;
    g->inHouse = false; g->roomNumber = -1; g->nights = 0;

    // 5) The room must be cleaned before anyone else can use it.
    room->status = RoomStatus::CLEANING;
    room->guestId = -1;
    housekeeping.enqueue(room->number);

    return {true, "Checked out. Room " + std::to_string(room->number) +
                  " joined the housekeeping queue (rooms waiting: " + std::to_string(housekeeping.size()) + ")."};
}

// The queue only allows removal from the FRONT, so a guest leaving the
// waitlist is handled by LAZY DELETION: their ticket is cancelled, and the
// stale queue entry is silently skipped when it reaches the front.
Result HotelSystem::leaveWaitlist(int guestId) {
    Guest* g = findGuest(guestId);
    if (!g) return {false, "No guest with ID " + std::to_string(guestId) + "."};
    if (!g->waiting) return {false, g->name + " is not on any waitlist."};
    g->waiting = false;
    g->waitTicket = 0;
    return {true, g->name + " left the " + roomTypeName(g->waitingFor) + " waitlist (entry will be skipped)."};
}

// Give a freshly available room to the first VALID guest waiting for its type.
string HotelSystem::assignFromWaitlist(Room& room) {
    if (room.status != RoomStatus::AVAILABLE) return "";
    LinkedQueue<WaitEntry>& q = waitlist[int(room.type)];
    while (!q.empty()) {
        WaitEntry e = q.dequeue();                               // FIFO: first come, first served
        Guest* g = findGuest(e.guestId);
        if (g && g->waiting && g->waitTicket == e.ticket) {      // skip cancelled (stale) entries
            occupyRoom(room, *g, e.nights);
            return "Waitlisted guest " + g->name + " (ID " + std::to_string(g->id) +
                   ") was automatically checked into room " + std::to_string(room.number) + ".";
        }
    }
    return "";
}

// ============================================================================
//  Housekeeping
// ============================================================================
Result HotelSystem::cleanNextRoom() {
    if (housekeeping.empty()) return {false, "No rooms are waiting to be cleaned."};
    int number = housekeeping.dequeue();                         // FIFO: dirtiest-longest first
    Room* room = roomPtr(number);
    room->status = RoomStatus::AVAILABLE;
    string msg = "Room " + std::to_string(number) + " is clean and available.";
    string extra = assignFromWaitlist(*room);
    if (!extra.empty()) msg += "\n  " + extra;
    return {true, msg};
}

// ============================================================================
//  Service requests (max-heap)
// ============================================================================
Result HotelSystem::addServiceRequest(int roomNumber, const string& description, int priority) {
    if (!findRoom(roomNumber)) return {false, "Room " + std::to_string(roomNumber) + " does not exist."};
    if (priority < 1 || priority > 5) return {false, "Priority must be 1-5."};
    ServiceRequest r; r.seq = nextRequestSeq++; r.roomNumber = roomNumber;
    r.description = description; r.priority = priority;
    serviceQueue.push(r);                                        // O(log n) sift-up
    return {true, "Request #" + std::to_string(r.seq) + " logged (priority " + std::to_string(priority) + ")."};
}

Result HotelSystem::serveNextRequest() {
    if (serviceQueue.empty()) return {false, "No pending service requests."};
    ServiceRequest r = serviceQueue.pop();                       // O(log n) sift-down
    return {true, "Dispatching staff -> Room " + std::to_string(r.roomNumber) + ": " + r.description +
                  " [priority " + std::to_string(r.priority) + ", request #" + std::to_string(r.seq) + "]"};
}

// ============================================================================
//  Undo (stack) - every undo is VALIDATED first, because later non-undoable
//  actions (check-out, housekeeping) may have made the old action irrelevant.
// ============================================================================
Result HotelSystem::undo() {
    if (undoStack.empty()) return {false, "Nothing to undo."};
    UndoAction a = undoStack.pop();
    Guest* g = findGuest(a.guestId);

    switch (a.type) {
    case UndoAction::REGISTER_GUEST: {
        if (!g) return {false, "Cannot undo '" + a.label + "': guest no longer exists."};
        if (g->inHouse || g->waiting || g->visits > 0)
            return {false, "Cannot undo '" + a.label + "': the guest already has stays/bookings. Action discarded."};
        guestsByName.remove(NameKey{Utils::toLower(g->name), g->id});
        guestsById.remove(g->id);
        delete g;
        return {true, "Undone: " + a.label};
    }
    case UndoAction::CHECK_IN: {
        if (!g || !g->inHouse || g->stayId != a.stayId)
            return {false, "Cannot undo '" + a.label + "': that stay has already ended. Action discarded."};
        if (!g->folio.empty())
            return {false, "Cannot undo '" + a.label + "': the bill already has charges. Action discarded."};
        Room* room = roomPtr(a.roomNumber);
        inHouse.remove(g->registerNode);
        g->registerNode = nullptr;
        g->inHouse = false; g->roomNumber = -1; g->nights = 0;
        room->status = RoomStatus::AVAILABLE; room->guestId = -1;
        string msg = "Undone: " + a.label;
        string extra = assignFromWaitlist(*room);   // keep the rule "no free room while people wait"
        if (!extra.empty()) msg += "\n  " + extra;
        return {true, msg};
    }
    case UndoAction::ADD_CHARGE: {
        if (!g || !g->inHouse || g->stayId != a.stayId)
            return {false, "Cannot undo '" + a.label + "': that bill was already settled. Action discarded."};
        int id = a.chargeId;
        if (!g->folio.removeFirst([&](const Charge& c) { return c.id == id; }))
            return {false, "Cannot undo '" + a.label + "': charge not found."};
        return {true, "Undone: " + a.label};
    }
    }
    return {false, "Unknown action."};
}

// ============================================================================
//  Reports
// ============================================================================
// Divide & conquer: total(lo..hi) = total(left half) + total(right half).
double HotelSystem::recursiveSum(int lo, int hi) const {
    if (lo > hi) return 0.0;                         // base case: empty
    if (lo == hi) return transactions[lo].amount;    // base case: one item
    int mid = lo + (hi - lo) / 2;
    return recursiveSum(lo, mid) + recursiveSum(mid + 1, hi);
}

double HotelSystem::totalRevenueRecursive() const { return recursiveSum(0, transactions.size() - 1); }

DynamicArray<Guest*> HotelSystem::topSpenders() const {
    DynamicArray<Guest*> all = allGuestsById();       // already in ID order
    // Merge sort is STABLE: guests who spent the same amount stay in ID order.
    Sorting::mergeSort(all, [](Guest* a, Guest* b) { return a->totalSpent > b->totalSpent; });
    return all;
}

// ============================================================================
//  Map input helper
// ============================================================================
int HotelSystem::locationFromInput(const string& text) const {
    string t = Utils::trim(text);
    if (t.empty()) return -1;
    bool digits = true;
    for (size_t i = 0; i < t.size(); i++) if (t[i] < '0' || t[i] > '9') digits = false;
    if (digits) {
        int n = std::atoi(t.c_str());
        if (n >= 100) return hotelMap.findLocation("Room " + t);   // "204" means Room 204
        if (n < hotelMap.vertexCount()) return n;                   // small number = location index
        return -1;
    }
    int idx = hotelMap.findLocation(t);
    if (idx == -1) idx = hotelMap.findLocation("Room " + t);
    return idx;
}

// ============================================================================
//  Printing
// ============================================================================
void HotelSystem::printRooms(const DynamicArray<Room>& list) const {
    if (list.empty()) { cout << "  (no rooms)\n"; return; }
    cout << "  Room  Floor  Type     Rate/night        Status      Guest\n";
    cout << "  ----  -----  -------  ----------------  ----------  -----\n";
    for (int i = 0; i < list.size(); i++) {
        const Room& r = list[i];
        cout << "  " << std::setw(4) << r.number << "  " << std::setw(5) << r.floor << "  "
             << Utils::padRight(roomTypeName(r.type), 7) << "  " << Utils::padRight(Utils::money(r.rate), 16)
             << "  " << Utils::padRight(roomStatusName(r.status), 10) << "  "
             << (r.guestId == -1 ? string("-") : std::to_string(r.guestId)) << "\n";
    }
}

void HotelSystem::printGuestTable(const DynamicArray<Guest*>& list) const {
    if (list.empty()) { cout << "  (no guests found)\n"; return; }
    cout << "  ID    Name                  Phone          Status               Visits  Total spent\n";
    cout << "  ----  --------------------  -------------  -------------------  ------  ----------------\n";
    for (int i = 0; i < list.size(); i++) {
        const Guest* g = list[i];
        string status = g->inHouse ? "In room " + std::to_string(g->roomNumber)
                      : g->waiting ? "Waitlist (" + roomTypeName(g->waitingFor) + ")"
                      : "Not staying";
        cout << "  " << g->id << "  " << Utils::padRight(g->name, 20) << "  " << Utils::padRight(g->phone, 13)
             << "  " << Utils::padRight(status, 19) << "  " << std::setw(6) << g->visits << "  "
             << Utils::money(g->totalSpent) << "\n";
    }
}

void HotelSystem::printInHouse(bool newestFirst) const {
    cout << "  In-house guests (" << inHouse.size() << "), " << (newestFirst ? "newest first (walking prev pointers)"
                                                                          : "oldest first (walking next pointers)") << ":\n";
    if (inHouse.empty()) { cout << "  (nobody is staying right now)\n"; return; }
    int pos = 1;
    auto show = [&](const int& id) {
        Guest* const* gp = guestsById.find(id);
        if (!gp) return;
        const Guest* g = *gp;
        cout << "   " << pos++ << ". [" << g->id << "] " << Utils::padRight(g->name, 20)
             << " Room " << g->roomNumber << ", " << g->nights << " night(s)\n";
    };
    if (newestFirst) inHouse.forEachBackward(show); else inHouse.forEachForward(show);
}

void HotelSystem::printFolio(int guestId) {
    Guest* g = findGuest(guestId);
    if (!g) { cout << "  No such guest.\n"; return; }
    if (!g->inHouse) { cout << "  " << g->name << " is not staying now, so there is no open bill.\n"; return; }
    cout << "  Open bill for " << g->name << " (room " << g->roomNumber << "):\n";
    if (g->folio.empty()) cout << "   (no extra charges yet)\n";
    g->folio.forEach([](const Charge& c) {
        cout << "   #" << std::setw(3) << c.id << "  " << Utils::padRight(c.description, 34) << Utils::money(c.amount) << "\n";
    });
    const Room* r = findRoom(g->roomNumber);
    cout << "   Extras total (recursive sum): " << Utils::money(folioTotal(guestId)) << "\n";
    cout << "   Room charge at checkout     : " << Utils::money(g->nights * r->rate) << "\n";
}

void HotelSystem::printWaitlists() const {
    for (int t = 0; t < NUM_ROOM_TYPES; t++) {
        cout << "  " << Utils::padRight(roomTypeName(RoomType(t)), 7) << " waitlist (front -> rear): ";
        if (waitlist[t].empty()) { cout << "(empty)\n"; continue; }
        bool first = true;
        waitlist[t].forEach([&](const WaitEntry& e) {
            Guest* const* gp = guestsById.find(e.guestId);
            bool valid = gp && (*gp)->waiting && (*gp)->waitTicket == e.ticket;
            cout << (first ? "" : " -> ") << e.guestId << (valid ? "" : "(cancelled)");
            first = false;
        });
        cout << "\n";
    }
}

void HotelSystem::printHousekeeping() const {
    cout << "  Housekeeping queue (front -> rear): ";
    if (housekeeping.empty()) cout << "(empty)";
    bool first = true;
    housekeeping.forEach([&](const int& n) { cout << (first ? "" : " -> ") << "Room " << n; first = false; });
    cout << "\n  [circular buffer: capacity " << housekeeping.capacity() << ", size " << housekeeping.size()
         << ", front index " << housekeeping.frontIndex() << ", rear index " << housekeeping.rearIndex() << "]\n";
}

void HotelSystem::printServiceQueue() const {
    if (serviceQueue.empty()) { cout << "  (no pending requests)\n"; return; }
    cout << "  Next to be served: Room " << serviceQueue.peek().roomNumber << " - " << serviceQueue.peek().description
         << " (priority " << serviceQueue.peek().priority << ")\n";
    cout << "  Heap array (index: priority/request#/room - description):\n";
    for (int i = 0; i < serviceQueue.size(); i++) {
        const ServiceRequest& r = serviceQueue.at(i);
        cout << "   [" << i << "] P" << r.priority << " #" << r.seq << " Room " << r.roomNumber << " - " << r.description;
        if (i > 0) cout << "   (parent = [" << (i - 1) / 2 << "])";
        cout << "\n";
    }
}

void HotelSystem::printUndoStack() const {
    cout << "  Undo stack (top first), " << undoStack.size() << " item(s):\n";
    if (undoStack.empty()) { cout << "   (empty)\n"; return; }
    int i = 0;
    undoStack.forEachTopDown([&](const UndoAction& a) {
        cout << "   " << (i++ == 0 ? "TOP -> " : "       ") << a.label << "\n";
    });
}

void HotelSystem::printOccupancy() const {
    int count[NUM_ROOM_TYPES][3] = {{0}};
    for (int i = 0; i < rooms.size(); i++) count[int(rooms[i].type)][int(rooms[i].status)]++;
    cout << "  Type     Available  Occupied  Cleaning\n";
    int occ = 0;
    for (int t = 0; t < NUM_ROOM_TYPES; t++) {
        cout << "  " << Utils::padRight(roomTypeName(RoomType(t)), 7) << "  " << std::setw(9) << count[t][0]
             << "  " << std::setw(8) << count[t][1] << "  " << std::setw(8) << count[t][2] << "\n";
        occ += count[t][1];
    }
    if (!rooms.empty())
        cout << "  Occupancy: " << occ << "/" << rooms.size() << " rooms ("
             << std::fixed << std::setprecision(1) << (100.0 * occ / rooms.size()) << "%)\n";
    cout.unsetf(std::ios::fixed);
}

void HotelSystem::printMapAdjacency() const {
    cout << "  Adjacency list (" << hotelMap.vertexCount() << " locations, " << hotelMap.edgeCount() << " walkways):\n";
    for (int v = 0; v < hotelMap.vertexCount(); v++) {
        cout << "  [" << std::setw(2) << v << "] " << Utils::padRight(hotelMap.nameOf(v) + (hotelMap.isExit(v) ? " (EXIT)" : ""), 19) << "-> ";
        bool first = true;
        hotelMap.neighbours(v).forEach([&](const Edge& e) {
            cout << (first ? "" : ", ") << hotelMap.nameOf(e.to) << "(" << e.weight << "m" << (e.blocked ? ",BLOCKED" : "") << ")";
            first = false;
        });
        cout << "\n";
    }
}

// ============================================================================
//  Inspector views
// ============================================================================
void HotelSystem::inspectDynamicArray() const {
    cout << "  Room inventory = DynamicArray<Room>\n";
    cout << "   size = " << rooms.size() << ", capacity = " << rooms.capacity()
         << ", times grown (doubled) = " << rooms.resizeCount() << "\n";
    cout << "   sizeof(Room) = " << sizeof(Room) << " bytes. Elements sit side by side in memory:\n";
    for (int i = 0; i < rooms.size(); i++) {
        cout << "   index " << std::setw(2) << i << "  @ " << static_cast<const void*>(&rooms[i])
             << "  Room " << rooms[i].number << "\n";
    }
    if (rooms.size() >= 2)
        cout << "   Address difference between index 0 and 1 = "
             << (reinterpret_cast<const char*>(&rooms[1]) - reinterpret_cast<const char*>(&rooms[0]))
             << " bytes (= sizeof(Room)). That is why rooms[i] is O(1).\n";
}

void HotelSystem::inspectAVL(bool traceDemo) {
    cout << "  Guest ID index = AVL tree (sideways: root at left, right child above)\n";
    guestsById.printSideways([](const int& k) { return std::to_string(k); });
    cout << "   size = " << guestsById.size() << ", height = " << guestsById.height()
         << ", rotations so far = " << guestsById.rotations
         << ", valid AVL = " << (guestsById.isValidAVL() ? "yes" : "NO") << "\n";
    if (!traceDemo) return;

    cout << "\n  --- Rotation demo on a scratch AVL tree (keys 10,20,30,40,50,25) ---\n";
    AVLTree<int, int> demo;
    demo.traceRotations = true;
    int keys[] = {10, 20, 30, 40, 50, 25};
    for (int k : keys) {
        cout << "  insert " << k << ":\n";
        demo.insert(k, k);
    }
    demo.printSideways([](const int& k) { return std::to_string(k); });
    cout << "   10,20,30 -> RR case (left rotation at 10)\n"
            "   40,50    -> RR case (left rotation at 30)\n"
            "   25       -> RL case (right rotation at 40, then left rotation at 20)\n";

    BST<int, int> plain;
    for (int k : keys) plain.insert(k, k);
    cout << "\n  Same keys in a PLAIN BST (no rotations), height " << plain.height() << " vs AVL height " << demo.height() << ":\n";
    plain.printSideways([](const int& k) { return std::to_string(k); });
}

void HotelSystem::inspectBST() const {
    cout << "  Guest name directory = BST keyed by (name, id)\n";
    guestsByName.printSideways([](const NameKey& k) { return k.lowerName + "#" + std::to_string(k.id); });
    cout << "   size = " << guestsByName.size() << ", height = " << guestsByName.height() << "\n";
}

void HotelSystem::inspectHeap() const {
    cout << "  Service requests = max-heap stored in an array\n";
    printServiceQueue();
    if (serviceQueue.empty()) return;
    cout << "  Same heap drawn level by level:\n";
    int n = serviceQueue.size(), levelStart = 0, levelSize = 1;
    while (levelStart < n) {
        cout << "   ";
        for (int i = levelStart; i < levelStart + levelSize && i < n; i++)
            cout << "[P" << serviceQueue.at(i).priority << " #" << serviceQueue.at(i).seq << "] ";
        cout << "\n";
        levelStart += levelSize;
        levelSize *= 2;
    }
}
