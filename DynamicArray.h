// ============================================================================
//  DynamicArray.h  -  MODULE 1 (Linear Structures): Dynamic Array
// ----------------------------------------------------------------------------
//  A resizable array, written from scratch (we do NOT use std::vector).
//
//  Used in the hotel for:
//    * The room inventory (rooms kept sorted by room number -> binary search)
//    * Copies of data handed to sorting algorithms
//    * Graph storage (list of locations, list of adjacency lists)
//    * Revenue/transaction history
//
//  Key idea: memory is one contiguous block, so element i is found
//  instantly (O(1)) with address = start + i * sizeof(T).
//  When the block is full we allocate a block TWICE as big, copy, and free
//  the old one. Doubling makes push_back O(1) "amortized".
// ============================================================================
#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include <stdexcept>

template <typename T>
class DynamicArray {
private:
    T*  data;       // pointer to the first element of the heap block
    int count;      // how many elements are actually stored
    int cap;        // how many elements the block can hold before growing
    int resizes;    // how many times we had to grow (shown in Inspector)

    // Allocate a bigger block, copy everything over, free the old block.
    // Cost: O(n) - but it happens rarely (only when full).
    void grow() {
        int newCap = (cap == 0) ? 4 : cap * 2;
        T* bigger = new T[newCap];
        for (int i = 0; i < count; i++) bigger[i] = data[i];
        delete[] data;
        data = bigger;
        cap = newCap;
        resizes++;
    }

public:
    DynamicArray() : data(nullptr), count(0), cap(0), resizes(0) {}

    explicit DynamicArray(int initialCapacity)
        : data(nullptr), count(0), cap(0), resizes(0) {
        if (initialCapacity > 0) { data = new T[initialCapacity]; cap = initialCapacity; }
    }

    // ---- Rule of Three: deep copy so two arrays never share one block ----
    DynamicArray(const DynamicArray& other)
        : data(nullptr), count(other.count), cap(other.cap), resizes(0) {
        if (cap > 0) {
            data = new T[cap];
            for (int i = 0; i < count; i++) data[i] = other.data[i];
        }
    }

    DynamicArray& operator=(const DynamicArray& other) {
        if (this == &other) return *this;           // self-assignment guard
        delete[] data;
        count = other.count; cap = other.cap; data = nullptr;
        if (cap > 0) {
            data = new T[cap];
            for (int i = 0; i < count; i++) data[i] = other.data[i];
        }
        return *this;
    }

    ~DynamicArray() { delete[] data; }

    // Add at the end. Amortized O(1).
    void push_back(const T& value) {
        if (count == cap) grow();
        data[count++] = value;
    }

    // Insert at position idx, shifting later elements right. O(n).
    // Used to keep the room list sorted when a new room is added.
    void insertAt(int idx, const T& value) {
        if (idx < 0 || idx > count) throw std::out_of_range("insertAt: bad index");
        if (count == cap) grow();
        for (int i = count; i > idx; i--) data[i] = data[i - 1];
        data[idx] = value;
        count++;
    }

    // Remove position idx, shifting later elements left. O(n).
    void removeAt(int idx) {
        if (idx < 0 || idx >= count) throw std::out_of_range("removeAt: bad index");
        for (int i = idx; i < count - 1; i++) data[i] = data[i + 1];
        count--;
    }

    void pop_back() {
        if (count == 0) throw std::out_of_range("pop_back on empty array");
        count--;
    }

    // O(1) random access - the superpower of arrays.
    T& operator[](int idx) {
        if (idx < 0 || idx >= count) throw std::out_of_range("index out of range");
        return data[idx];
    }
    const T& operator[](int idx) const {
        if (idx < 0 || idx >= count) throw std::out_of_range("index out of range");
        return data[idx];
    }

    T& back() { return (*this)[count - 1]; }

    int  size()        const { return count; }
    int  capacity()    const { return cap; }
    int  resizeCount() const { return resizes; }
    bool empty()       const { return count == 0; }
    void clear()             { count = 0; }   // keeps the memory block
};

#endif
