// ============================================================================
//  Stack.h  -  MODULE 1 (Linear Structures): Stack (LIFO)
// ----------------------------------------------------------------------------
//  Last In, First Out - like a stack of plates. Built on a linked chain of
//  nodes, so it never fills up and push/pop are always O(1).
//
//  Used in the hotel for:
//    * UNDO: every undoable front-desk action is pushed; "Undo" pops the
//      most recent one and reverses it.
//    * Reversing a path: graph algorithms discover a route backwards
//      (destination -> parent -> ... -> start); pushing those steps onto a
//      stack and popping them prints the route in the right order.
//    * Iterative DFS (shows how a stack replaces recursion).
// ============================================================================
#ifndef STACK_H
#define STACK_H

#include <stdexcept>

template <typename T>
class Stack {
private:
    struct Node {
        T     value;
        Node* below;
        Node(const T& v, Node* b) : value(v), below(b) {}
    };
    Node* topNode;
    int   count;

public:
    Stack() : topNode(nullptr), count(0) {}
    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;
    ~Stack() { clear(); }

    void push(const T& v) {           // O(1)
        topNode = new Node(v, topNode);
        count++;
    }

    T pop() {                         // O(1)
        if (topNode == nullptr) throw std::out_of_range("pop on empty stack");
        Node* old = topNode;
        T v = old->value;
        topNode = old->below;
        delete old;
        count--;
        return v;
    }

    T& peek() {                       // O(1)
        if (topNode == nullptr) throw std::out_of_range("peek on empty stack");
        return topNode->value;
    }

    // Visit from top to bottom (used by the Inspector to show the stack).
    template <typename Fn>
    void forEachTopDown(Fn fn) const {
        for (Node* cur = topNode; cur != nullptr; cur = cur->below) fn(cur->value);
    }

    void clear() { while (topNode != nullptr) pop(); }
    int  size()  const { return count; }
    bool empty() const { return count == 0; }
};

#endif
