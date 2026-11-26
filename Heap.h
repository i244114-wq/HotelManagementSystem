// ============================================================================
//  Heap.h  -  MODULE 2 (Hierarchical Structures): Binary Heap / Priority Queue
// ----------------------------------------------------------------------------
//  A complete binary tree stored inside an ARRAY (our DynamicArray):
//      parent(i) = (i - 1) / 2      left(i) = 2i + 1      right(i) = 2i + 2
//  Heap rule: every parent has higher priority than its children, so the
//  most important item is ALWAYS at index 0.
//      peek  O(1)     push  O(log n) (sift up)     pop  O(log n) (sift down)
//
//  The template takes a "HigherPriority" rule, so ONE class gives us both:
//    * MAX-HEAP -> SERVICE / MAINTENANCE REQUESTS: the most urgent request
//      (e.g. "water leak", priority 5) is served before "extra towels" (1).
//      Ties are broken by arrival sequence number (earlier first) so equal
//      priorities are treated fairly - heaps are NOT naturally stable.
//    * MIN-HEAP -> Dijkstra and Prim on the hotel map: "give me the closest
//      unvisited location / cheapest cable next".
// ============================================================================
#ifndef HEAP_H
#define HEAP_H

#include <stdexcept>
#include "DynamicArray.h"

template <typename T, typename HigherPriority>
class Heap {
private:
    DynamicArray<T> items;
    HigherPriority  higher;    // higher(a, b) == true  ->  a must sit above b

    static void swapItems(T& a, T& b) { T t = a; a = b; b = t; }

    // New item starts at the bottom and climbs while it beats its parent.
    void siftUp(int i) {
        while (i > 0) {
            int parent = (i - 1) / 2;
            if (higher(items[i], items[parent])) {
                swapItems(items[i], items[parent]);
                i = parent;
            } else break;
        }
    }

    // Item at i sinks while one of its children beats it.
    void siftDown(int i) {
        int n = items.size();
        while (true) {
            int left = 2 * i + 1, right = 2 * i + 2, best = i;
            if (left  < n && higher(items[left],  items[best])) best = left;
            if (right < n && higher(items[right], items[best])) best = right;
            if (best == i) break;
            swapItems(items[i], items[best]);
            i = best;
        }
    }

public:
    Heap() {}
    explicit Heap(HigherPriority rule) : higher(rule) {}

    void push(const T& v) { items.push_back(v); siftUp(items.size() - 1); }

    T pop() {
        if (items.empty()) throw std::out_of_range("pop on empty heap");
        T top = items[0];
        items[0] = items[items.size() - 1];   // move last leaf to the root
        items.pop_back();
        if (!items.empty()) siftDown(0);      // let it sink to its place
        return top;
    }

    const T& peek() const {
        if (items.empty()) throw std::out_of_range("peek on empty heap");
        return items[0];
    }

    int  size()  const { return items.size(); }
    bool empty() const { return items.empty(); }
    void clear()       { items.clear(); }

    // Raw array view for the Inspector (shows the array-as-tree layout).
    const T& at(int i) const { return items[i]; }
};

#endif
