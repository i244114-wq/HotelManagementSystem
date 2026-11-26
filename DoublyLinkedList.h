// ============================================================================
//  DoublyLinkedList.h  -  MODULE 1 (Linear Structures): Doubly Linked List
// ----------------------------------------------------------------------------
//  Each node knows BOTH neighbours: prev and next.
//
//  Used in the hotel for: the IN-HOUSE GUEST REGISTER (who is staying now).
//    * Check-in  -> pushBack(), returns a pointer to the new node.  O(1)
//    * The guest record stores that node pointer.
//    * Check-out -> remove(node). Because the node knows its prev AND next,
//      we unlink it directly in O(1) - no searching, no shifting.
//    * Print oldest-first (forward) or newest-first (backward) for free.
//
//  A singly list cannot do O(1) removal from the middle (it would need to
//  search for the previous node), and an array would need to shift items.
// ============================================================================
#ifndef DOUBLY_LINKED_LIST_H
#define DOUBLY_LINKED_LIST_H

#include <stdexcept>

template <typename T>
class DoublyLinkedList {
public:
    struct Node {
        T     value;
        Node* prev;
        Node* next;
        explicit Node(const T& v) : value(v), prev(nullptr), next(nullptr) {}
    };

private:
    Node* head;
    Node* tail;
    int   count;

public:
    DoublyLinkedList() : head(nullptr), tail(nullptr), count(0) {}
    // Copying a list whose node pointers are stored elsewhere would be unsafe.
    DoublyLinkedList(const DoublyLinkedList&) = delete;
    DoublyLinkedList& operator=(const DoublyLinkedList&) = delete;
    ~DoublyLinkedList() { clear(); }

    // O(1). Returns the node so the caller can remove it later in O(1).
    Node* pushBack(const T& v) {
        Node* n = new Node(v);
        if (tail == nullptr) { head = tail = n; }
        else { n->prev = tail; tail->next = n; tail = n; }
        count++;
        return n;
    }

    // O(1) removal of ANY node, given a pointer to it.
    // We simply make its neighbours point at each other, then free it.
    void remove(Node* n) {
        if (n == nullptr) return;
        if (n->prev != nullptr) n->prev->next = n->next; else head = n->next;
        if (n->next != nullptr) n->next->prev = n->prev; else tail = n->prev;
        delete n;
        count--;
    }

    template <typename Fn>
    void forEachForward(Fn fn) const {
        for (Node* cur = head; cur != nullptr; cur = cur->next) fn(cur->value);
    }
    template <typename Fn>
    void forEachBackward(Fn fn) const {
        for (Node* cur = tail; cur != nullptr; cur = cur->prev) fn(cur->value);
    }

    void clear() {
        while (head != nullptr) { Node* nxt = head->next; delete head; head = nxt; }
        tail = nullptr; count = 0;
    }

    Node* first() const { return head; }
    Node* last()  const { return tail; }
    int   size()  const { return count; }
    bool  empty() const { return count == 0; }
};

#endif
