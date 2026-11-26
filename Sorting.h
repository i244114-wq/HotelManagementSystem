// ============================================================================
//  Sorting.h  -  MODULE 4 (Data Processing): Sorting Algorithms
// ----------------------------------------------------------------------------
//  Six classic algorithms, all written from scratch, all generic:
//      sort(array, less, stats)    where less(a, b) == true  ->  a goes first.
//
//   Algorithm   Best        Average     Worst       Extra memory  Stable?
//   ---------   ---------   ---------   ---------   ------------  -------
//   Bubble      O(n)        O(n^2)      O(n^2)      O(1)          yes
//   Selection   O(n^2)      O(n^2)      O(n^2)      O(1)          no
//   Insertion   O(n)        O(n^2)      O(n^2)      O(1)          yes
//   Merge       O(n log n)  O(n log n)  O(n log n)  O(n)          yes   (recursive)
//   Quick       O(n log n)  O(n log n)  O(n^2)*     O(log n)      no    (recursive)
//   Heap        O(n log n)  O(n log n)  O(n log n)  O(1)          no
//   * median-of-three pivot makes the worst case very unlikely in practice,
//     and sorted / reversed input becomes a GOOD case instead of the worst.
//
//  Where the hotel uses them:
//    * Reports: rooms by price, guests by total spending (MERGE sort - stable,
//      so guests with equal spending keep their ID order).
//    * Kruskal's MST: edges sorted by length (merge sort).
//    * Benchmark menu: all six raced on random / sorted / reversed data.
// ============================================================================
#ifndef SORTING_H
#define SORTING_H

#include "DynamicArray.h"

struct SortStats {
    long long comparisons = 0;
    long long moves = 0;      // swaps or element writes
};

namespace Sorting {

template <typename T>
inline void swapVals(T& a, T& b) { T t = a; a = b; b = t; }

// ------------------------------- Bubble ------------------------------------
// Repeatedly swap neighbours that are in the wrong order; the biggest value
// "bubbles" to the end each pass. Stops early if a pass makes no swaps.
template <typename T, typename Less>
void bubbleSort(DynamicArray<T>& a, Less less, SortStats& st) {
    int n = a.size();
    for (int pass = 0; pass < n - 1; pass++) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - pass; j++) {
            st.comparisons++;
            if (less(a[j + 1], a[j])) { swapVals(a[j], a[j + 1]); st.moves++; swapped = true; }
        }
        if (!swapped) break;                 // already sorted -> O(n) best case
    }
}

// ------------------------------ Selection ----------------------------------
// Find the smallest remaining item and put it in the next position.
template <typename T, typename Less>
void selectionSort(DynamicArray<T>& a, Less less, SortStats& st) {
    int n = a.size();
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++) {
            st.comparisons++;
            if (less(a[j], a[minIdx])) minIdx = j;
        }
        if (minIdx != i) { swapVals(a[i], a[minIdx]); st.moves++; }
    }
}

// ------------------------------ Insertion ----------------------------------
// Like sorting playing cards in your hand: take the next card and slide it
// left until it is in place. Excellent on nearly-sorted data.
template <typename T, typename Less>
void insertionSort(DynamicArray<T>& a, Less less, SortStats& st) {
    int n = a.size();
    for (int i = 1; i < n; i++) {
        T key = a[i];
        int j = i - 1;
        while (j >= 0) {
            st.comparisons++;
            if (less(key, a[j])) { a[j + 1] = a[j]; st.moves++; j--; }
            else break;
        }
        a[j + 1] = key;
    }
}

// -------------------------------- Merge ------------------------------------
// RECURSIVE divide & conquer: split in half, sort each half, merge them.
template <typename T, typename Less>
void mergeRange(DynamicArray<T>& a, DynamicArray<T>& tmp, int lo, int mid, int hi, Less& less, SortStats& st) {
    int i = lo, j = mid + 1, k = lo;
    while (i <= mid && j <= hi) {
        st.comparisons++;
        // "<=" behaviour (take from the left on ties) keeps the sort STABLE
        if (less(a[j], a[i])) tmp[k++] = a[j++];
        else                  tmp[k++] = a[i++];
        st.moves++;
    }
    while (i <= mid) { tmp[k++] = a[i++]; st.moves++; }
    while (j <= hi)  { tmp[k++] = a[j++]; st.moves++; }
    for (int x = lo; x <= hi; x++) a[x] = tmp[x];
}

template <typename T, typename Less>
void mergeSortRec(DynamicArray<T>& a, DynamicArray<T>& tmp, int lo, int hi, Less& less, SortStats& st) {
    if (lo >= hi) return;                         // base case: 0 or 1 element is sorted
    int mid = lo + (hi - lo) / 2;
    mergeSortRec(a, tmp, lo, mid, less, st);      // sort left half
    mergeSortRec(a, tmp, mid + 1, hi, less, st);  // sort right half
    mergeRange(a, tmp, lo, mid, hi, less, st);    // combine
}

template <typename T, typename Less>
void mergeSort(DynamicArray<T>& a, Less less, SortStats& st) {
    if (a.size() < 2) return;
    DynamicArray<T> tmp(a);                       // one scratch buffer, reused by every merge
    mergeSortRec(a, tmp, 0, a.size() - 1, less, st);
}

// -------------------------------- Quick ------------------------------------
// RECURSIVE: pick a pivot, put smaller items left / bigger right, recurse.
// Median-of-three pivot (first, middle, last) avoids the O(n^2) disaster on
// already-sorted input. We recurse into the SMALLER side and loop on the
// larger side, so the recursion depth stays O(log n) (no stack overflow).
template <typename T, typename Less>
int partition(DynamicArray<T>& a, int lo, int hi, Less& less, SortStats& st) {
    int mid = lo + (hi - lo) / 2;
    st.comparisons += 3;
    if (less(a[mid], a[lo])) swapVals(a[mid], a[lo]);
    if (less(a[hi],  a[lo])) swapVals(a[hi],  a[lo]);
    if (less(a[hi],  a[mid])) swapVals(a[hi], a[mid]);
    swapVals(a[mid], a[hi]);                      // median now sits at a[hi] as the pivot
    T pivot = a[hi];
    int i = lo - 1;
    for (int j = lo; j < hi; j++) {
        st.comparisons++;
        if (less(a[j], pivot)) { i++; swapVals(a[i], a[j]); st.moves++; }
    }
    swapVals(a[i + 1], a[hi]); st.moves++;
    return i + 1;                                 // pivot's final position
}

template <typename T, typename Less>
void quickSortRec(DynamicArray<T>& a, int lo, int hi, Less& less, SortStats& st) {
    while (lo < hi) {
        int p = partition(a, lo, hi, less, st);
        if (p - lo < hi - p) { quickSortRec(a, lo, p - 1, less, st); lo = p + 1; }
        else                 { quickSortRec(a, p + 1, hi, less, st); hi = p - 1; }
    }
}

template <typename T, typename Less>
void quickSort(DynamicArray<T>& a, Less less, SortStats& st) {
    if (a.size() < 2) return;
    quickSortRec(a, 0, a.size() - 1, less, st);
}

// --------------------------------- Heap ------------------------------------
// Build a max-heap inside the array, then repeatedly move the max to the end.
template <typename T, typename Less>
void heapSiftDown(DynamicArray<T>& a, int i, int n, Less& less, SortStats& st) {
    while (true) {
        int l = 2 * i + 1, r = 2 * i + 2, big = i;
        if (l < n) { st.comparisons++; if (less(a[big], a[l])) big = l; }
        if (r < n) { st.comparisons++; if (less(a[big], a[r])) big = r; }
        if (big == i) return;
        swapVals(a[i], a[big]); st.moves++;
        i = big;
    }
}

template <typename T, typename Less>
void heapSort(DynamicArray<T>& a, Less less, SortStats& st) {
    int n = a.size();
    for (int i = n / 2 - 1; i >= 0; i--) heapSiftDown(a, i, n, less, st);   // build heap O(n)
    for (int end = n - 1; end > 0; end--) {
        swapVals(a[0], a[end]); st.moves++;                                 // max to the back
        heapSiftDown(a, 0, end, less, st);
    }
}

// Convenience overloads without stats
template <typename T, typename Less> void mergeSort(DynamicArray<T>& a, Less less) { SortStats s; mergeSort(a, less, s); }
template <typename T, typename Less> void quickSort(DynamicArray<T>& a, Less less) { SortStats s; quickSort(a, less, s); }

template <typename T, typename Less>
bool isSorted(const DynamicArray<T>& a, Less less) {
    for (int i = 1; i < a.size(); i++) if (less(a[i], a[i - 1])) return false;
    return true;
}

} // namespace Sorting

#endif
