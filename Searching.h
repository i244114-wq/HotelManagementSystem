// ============================================================================
//  Searching.h  -  MODULE 4 (Data Processing): Searching Algorithms
// ----------------------------------------------------------------------------
//  LINEAR search: check items one by one.          O(n), works on ANY order.
//  BINARY search: halve a SORTED range each step.  O(log n), needs sorted data.
//
//  Where the hotel uses them:
//    * Binary search  -> find a room by number (room list is kept sorted by
//                        number), and check if a new room number already exists.
//    * Lower bound    -> "rooms priced between Rs. X and Rs. Y" on a copy of
//                        the rooms sorted by price.
//    * Linear search  -> "guests whose name OR phone CONTAINS some text".
//                        Substring matches have no order to exploit, so no
//                        tree or binary search can help: every guest must be
//                        checked. Also "find available room of type Double".
//
//  binarySearchRecursive() is the same algorithm written recursively
//  (Module 4 recursion showcase) - results are identical.
// ============================================================================
#ifndef SEARCHING_H
#define SEARCHING_H

#include "DynamicArray.h"

namespace Searching {

// Returns index of first element where match(element) is true, or -1.
template <typename T, typename Pred>
int linearSearch(const DynamicArray<T>& a, Pred match, long long* comparisons = nullptr) {
    for (int i = 0; i < a.size(); i++) {
        if (comparisons) (*comparisons)++;
        if (match(a[i])) return i;
    }
    return -1;
}

// Collect the indices of ALL matching elements.
template <typename T, typename Pred>
DynamicArray<int> linearSearchAll(const DynamicArray<T>& a, Pred match) {
    DynamicArray<int> hits;
    for (int i = 0; i < a.size(); i++) if (match(a[i])) hits.push_back(i);
    return hits;
}

// Array must be sorted ascending by keyOf(element). Returns index or -1.
template <typename T, typename K, typename KeyOf>
int binarySearch(const DynamicArray<T>& a, const K& target, KeyOf keyOf, long long* comparisons = nullptr) {
    int lo = 0, hi = a.size() - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;        // avoids (lo+hi) integer overflow
        K midKey = keyOf(a[mid]);
        if (comparisons) (*comparisons)++;
        if (midKey == target) return mid;
        if (midKey < target) lo = mid + 1;   // target is in the right half
        else                 hi = mid - 1;   // target is in the left half
    }
    return -1;
}

// Recursive version of the same idea.
template <typename T, typename K, typename KeyOf>
int binarySearchRecursive(const DynamicArray<T>& a, const K& target, KeyOf keyOf, int lo, int hi) {
    if (lo > hi) return -1;                                  // base case: empty range
    int mid = lo + (hi - lo) / 2;
    K midKey = keyOf(a[mid]);
    if (midKey == target) return mid;                        // base case: found
    if (midKey < target) return binarySearchRecursive(a, target, keyOf, mid + 1, hi);
    return binarySearchRecursive(a, target, keyOf, lo, mid - 1);
}

// First index whose key is >= target (a.size() if none). Used for ranges
// and for finding WHERE to insert a new room so the array stays sorted.
template <typename T, typename K, typename KeyOf>
int lowerBound(const DynamicArray<T>& a, const K& target, KeyOf keyOf) {
    int lo = 0, hi = a.size();               // search space is [lo, hi)
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (keyOf(a[mid]) < target) lo = mid + 1;
        else hi = mid;
    }
    return lo;
}

} // namespace Searching

#endif
