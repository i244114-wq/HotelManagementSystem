// ============================================================================
//  SinglyLinkedList.h  -  MODULE 1 (Linear Structures): Singly Linked List
// ----------------------------------------------------------------------------
//  Each node holds a value and ONE pointer: "who comes after me".
//  We keep both a head pointer and a tail pointer, so adding to the end is
//  O(1) instead of walking the whole chain.
//
//  Used in the hotel for:
//    * A guest's FOLIO (bill): every charge (room service, minibar...) is
//      appended to the end. Bills only grow at the end and are read
//      start-to-finish, which is exactly what a singly linked list is good at.
//    * Adjacency lists of the hotel map graph (each location's neighbours).
//
//  Recursion showcase: sumRecursive() totals a bill by asking
//  "my amount + the total of everything after me".
// ============================================================================
#ifndef SINGLY_LINKED_LIST_H
#define SINGLY_LINKED_LIST_H

#include <stdexcept>

template <typename T>
class SinglyLinkedList {
public:
    struct Node {
        T     value;
        Node* next;
        explicit Node(const T& v) : value(v), next(nullptr) {}
    };

private:
    Node* head;
    Node* tail;
    int   count;

    void copyFrom(const SinglyLinkedList& other) {
        for (Node* cur = other.head; cur != nullptr; cur = cur->next) pushBack(cur->value);
    }

public:
    SinglyLinkedList() : head(nullptr), tail(nullptr), count(0) {}
    SinglyLinkedList(const SinglyLinkedList& other) : head(nullptr), tail(nullptr), count(0) { copyFrom(other); }
    SinglyLinkedList& operator=(const SinglyLinkedList& other) {
        if (this != &other) { clear(); copyFrom(other); }
        return *this;
    }
    ~SinglyLinkedList() { clear(); }

    // O(1) thanks to the tail pointer.
    void pushBack(const T& v) {
        Node* n = new Node(v);
        if (tail == nullptr) { head = tail = n; }
        else { tail->next = n; tail = n; }
        count++;
    }

    // O(1).
    void pushFront(const T& v) {
        Node* n = new Node(v);
        n->next = head;
        head = n;
        if (tail == nullptr) tail = n;
        count++;
    }

    // O(1).
    T popFront() {
        if (head == nullptr) throw std::out_of_range("popFront on empty list");
        Node* old = head;
        T v = old->value;
        head = head->next;
        if (head == nullptr) tail = nullptr;
        delete old;
        count--;
        return v;
    }

    // Remove the FIRST element for which match(value) is true. O(n):
    // a singly list has no "previous" pointer, so we must walk from the head
    // while remembering the previous node.
    template <typename Pred>
    bool removeFirst(Pred match) {
        Node* prev = nullptr;
        Node* cur  = head;
        while (cur != nullptr) {
            if (match(cur->value)) {
                if (prev == nullptr) head = cur->next; else prev->next = cur->next;
                if (cur == tail) tail = prev;
                delete cur;
                count--;
                return true;
            }
            prev = cur;
            cur  = cur->next;
        }
        return false;
    }

    // Find the first element matching a condition. O(n). Returns nullptr if none.
    template <typename Pred>
    T* findFirst(Pred match) {
        for (Node* cur = head; cur != nullptr; cur = cur->next)
            if (match(cur->value)) return &cur->value;
        return nullptr;
    }

    // Visit every element front-to-back.
    template <typename Fn>
    void forEach(Fn fn) const {
        for (Node* cur = head; cur != nullptr; cur = cur->next) fn(cur->value);
    }
    template <typename Fn>
    void forEachMutable(Fn fn) {
        for (Node* cur = head; cur != nullptr; cur = cur->next) fn(cur->value);
    }

    // RECURSION: total = (amount of this node) + (total of the rest).
    // Base case: an empty chain (nullptr) totals 0.
    template <typename AmountFn>
    static double sumFrom(const Node* node, AmountFn amountOf) {
        if (node == nullptr) return 0.0;                         // base case
        return amountOf(node->value) + sumFrom(node->next, amountOf); // recursive step
    }
    template <typename AmountFn>
    double sumRecursive(AmountFn amountOf) const { return sumFrom(head, amountOf); }

    void clear() {
        while (head != nullptr) {
            Node* nxt = head->next;
            delete head;
            head = nxt;
        }
        tail = nullptr;
        count = 0;
    }

    Node* first() const { return head; }
    int   size()  const { return count; }
    bool  empty() const { return count == 0; }
};

#endif
