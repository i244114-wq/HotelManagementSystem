// ============================================================================
//  Queue.h  -  MODULE 1 (Linear Structures): Queues (FIFO)
// ----------------------------------------------------------------------------
//  First In, First Out - like a line at the reception desk.
//  Two different implementations are provided ON PURPOSE, because the hotel
//  has two different queuing situations:
//
//  1) LinkedQueue  (linked nodes, unlimited size)
//       -> ROOM WAITLIST: we cannot know how many guests will be waiting,
//          so the queue must grow freely.
//       -> BFS on the hotel map.
//
//  2) CircularQueue (fixed-size array that wraps around)
//       -> HOUSEKEEPING QUEUE: a room can be "waiting to be cleaned" at most
//          once, so the queue can NEVER hold more items than the number of
//          rooms. A fixed array is perfect: no per-item memory allocation and
//          great cache locality. The front/rear indices wrap around with
//          modulo (%), so space freed at the front is reused.
// ============================================================================
#ifndef QUEUE_H
#define QUEUE_H

#include <stdexcept>

// ----------------------------- LinkedQueue ---------------------------------
template <typename T>
class LinkedQueue {
private:
    struct Node {
        T     value;
        Node* next;
        explicit Node(const T& v) : value(v), next(nullptr) {}
    };
    Node* frontNode;   // people leave from here
    Node* rearNode;    // people join here
    int   count;

public:
    LinkedQueue() : frontNode(nullptr), rearNode(nullptr), count(0) {}
    LinkedQueue(const LinkedQueue&) = delete;
    LinkedQueue& operator=(const LinkedQueue&) = delete;
    ~LinkedQueue() { clear(); }

    void enqueue(const T& v) {        // O(1)
        Node* n = new Node(v);
        if (rearNode == nullptr) frontNode = rearNode = n;
        else { rearNode->next = n; rearNode = n; }
        count++;
    }

    T dequeue() {                     // O(1)
        if (frontNode == nullptr) throw std::out_of_range("dequeue on empty queue");
        Node* old = frontNode;
        T v = old->value;
        frontNode = frontNode->next;
        if (frontNode == nullptr) rearNode = nullptr;
        delete old;
        count--;
        return v;
    }

    T& peek() {
        if (frontNode == nullptr) throw std::out_of_range("peek on empty queue");
        return frontNode->value;
    }

    // Is some value already waiting? O(n) - used to stop double-booking a waitlist.
    template <typename Pred>
    bool contains(Pred match) const {
        for (Node* cur = frontNode; cur != nullptr; cur = cur->next)
            if (match(cur->value)) return true;
        return false;
    }

    template <typename Fn>
    void forEach(Fn fn) const {
        for (Node* cur = frontNode; cur != nullptr; cur = cur->next) fn(cur->value);
    }

    void clear() { while (frontNode != nullptr) dequeue(); }
    int  size()  const { return count; }
    bool empty() const { return count == 0; }
};

// ---------------------------- CircularQueue --------------------------------
template <typename T>
class CircularQueue {
private:
    T*  buffer;
    int cap;
    int frontIdx;   // index of the element that leaves next
    int count;

public:
    explicit CircularQueue(int capacity) : buffer(nullptr), cap(capacity), frontIdx(0), count(0) {
        if (capacity <= 0) throw std::invalid_argument("capacity must be positive");
        buffer = new T[capacity];
    }
    CircularQueue(const CircularQueue&) = delete;
    CircularQueue& operator=(const CircularQueue&) = delete;
    ~CircularQueue() { delete[] buffer; }

    bool isFull()  const { return count == cap; }
    bool empty()   const { return count == 0; }
    int  size()    const { return count; }
    int  capacity() const { return cap; }

    // Rear position = (front + count) % cap  -> wraps around to index 0.
    void enqueue(const T& v) {        // O(1)
        if (isFull()) throw std::overflow_error("circular queue is full");
        buffer[(frontIdx + count) % cap] = v;
        count++;
    }

    T dequeue() {                     // O(1)
        if (empty()) throw std::out_of_range("dequeue on empty queue");
        T v = buffer[frontIdx];
        frontIdx = (frontIdx + 1) % cap;
        count--;
        return v;
    }

    T& peek() {
        if (empty()) throw std::out_of_range("peek on empty queue");
        return buffer[frontIdx];
    }

    // Grow the buffer (only needed when the hotel adds new rooms).
    // Elements are copied out in queue order, so the order is preserved.
    void resize(int newCap) {
        if (newCap < count) throw std::invalid_argument("new capacity too small");
        T* nb = new T[newCap];
        for (int i = 0; i < count; i++) nb[i] = buffer[(frontIdx + i) % cap];
        delete[] buffer;
        buffer = nb; cap = newCap; frontIdx = 0;
    }

    template <typename Fn>
    void forEach(Fn fn) const {
        for (int i = 0; i < count; i++) fn(buffer[(frontIdx + i) % cap]);
    }

    // Raw position info for the Inspector (to show the wrap-around).
    int frontIndex() const { return frontIdx; }
    int rearIndex()  const { return (frontIdx + count) % cap; }
};

#endif
