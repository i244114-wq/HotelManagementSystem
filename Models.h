// ============================================================================
//  Models.h  -  the "things" in our hotel (plain data records)
// ============================================================================
#ifndef MODELS_H
#define MODELS_H

#include <string>
#include "SinglyLinkedList.h"
#include "DoublyLinkedList.h"

enum class RoomType   { SINGLE = 0, DOUBLE = 1, SUITE = 2 };
enum class RoomStatus { AVAILABLE, OCCUPIED, CLEANING };
const int NUM_ROOM_TYPES = 3;

inline std::string roomTypeName(RoomType t) {
    switch (t) {
        case RoomType::SINGLE: return "Single";
        case RoomType::DOUBLE: return "Double";
        default:               return "Suite";
    }
}
inline std::string roomStatusName(RoomStatus s) {
    switch (s) {
        case RoomStatus::AVAILABLE: return "Available";
        case RoomStatus::OCCUPIED:  return "Occupied";
        default:                    return "Cleaning";
    }
}

struct Room {
    int        number  = 0;
    int        floor   = 0;
    RoomType   type    = RoomType::SINGLE;
    double     rate    = 0.0;          // price per night (Rs.)
    RoomStatus status  = RoomStatus::AVAILABLE;
    int        guestId = -1;           // who is inside (-1 = nobody)
};

struct Charge {                        // one line on a guest's bill
    int         id     = 0;
    std::string description;
    double      amount = 0.0;
};

struct Guest {
    int         id = 0;
    std::string name;
    std::string phone;

    // current stay
    bool inHouse    = false;
    int  roomNumber = -1;
    int  nights     = 0;
    int  stayId     = 0;               // increases on every check-in (used to validate undo)
    SinglyLinkedList<Charge> folio;    // the running bill (singly linked list)
    DoublyLinkedList<int>::Node* registerNode = nullptr;  // where this guest sits in the in-house list

    // waitlist
    bool     waiting      = false;
    RoomType waitingFor   = RoomType::SINGLE;
    int      waitTicket   = 0;         // matches the ticket in the queue entry (lazy deletion)

    // history
    double totalSpent = 0.0;
    int    visits     = 0;
};

// One place in a waitlist queue.
struct WaitEntry {
    int guestId = 0;
    int nights  = 0;
    int ticket  = 0;                   // if the guest cancels, guest.waitTicket changes -> entry is stale
};

struct ServiceRequest {
    int         seq        = 0;        // arrival order (tie-breaker)
    int         roomNumber = 0;
    std::string description;
    int         priority   = 1;        // 1 = low ... 5 = emergency
};

// Max-heap rule: higher priority first; equal priority -> who asked first.
struct MoreUrgent {
    bool operator()(const ServiceRequest& a, const ServiceRequest& b) const {
        if (a.priority != b.priority) return a.priority > b.priority;
        return a.seq < b.seq;
    }
};

struct Transaction {                   // a completed, paid stay
    int         guestId = 0;
    std::string guestName;
    int         roomNumber = 0;
    int         nights = 0;
    double      amount = 0.0;
};

// Key for the name-directory BST. Two guests may share a name, so the ID is
// part of the key to keep every key unique.
struct NameKey {
    std::string lowerName;
    int         id = 0;
    bool operator<(const NameKey& o) const {
        if (lowerName != o.lowerName) return lowerName < o.lowerName;
        return id < o.id;
    }
};

// One entry on the Undo stack.
struct UndoAction {
    enum Type { REGISTER_GUEST, CHECK_IN, ADD_CHARGE } type = REGISTER_GUEST;
    int guestId    = 0;
    int roomNumber = 0;
    int stayId     = 0;
    int chargeId   = 0;
    std::string label;
};

struct Result {                        // what an operation reports back to the menu
    bool        ok = false;
    std::string message;
};

#endif
