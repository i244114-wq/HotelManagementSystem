// ============================================================================
//  Graph.h  -  MODULE 3 (Network Analysis & Graph Algorithms)
// ----------------------------------------------------------------------------
//  The HOTEL MAP as a weighted, undirected graph.
//    * Vertex = a place (Lobby, Pool, Elevator-1, Corridor-2A, Room 204 ...)
//    * Edge   = a walkway between two places, weight = walking distance (m)
//
//  Representation: ADJACENCY LIST
//    adj[v] is a singly linked list of {neighbour, distance, blocked}.
//    A hotel is SPARSE: each place touches only 2-4 others. With V places
//    and E walkways, a list uses O(V + E) memory, while an adjacency MATRIX
//    would use O(V^2) cells, almost all of them "no walkway".
//
//  Algorithms (all from scratch, using OUR queue / stack / heap / sort):
//    BFS        -> route with the FEWEST hallway segments; level-by-level tour
//    DFS        -> recursive + iterative; "is every area still reachable?"
//                  after a corridor is blocked for maintenance
//    Dijkstra   -> SHORTEST WALKING DISTANCE to a room; nearest emergency exit
//    Kruskal    -> MINIMUM SPANNING TREE: least cable to network every area
//    Prim       -> same MST via a different strategy (results must match)
//
//  Bellman-Ford is deliberately NOT used: distances can never be negative
//  in a building, and Bellman-Ford is O(V*E) versus Dijkstra's O(E log V).
// ============================================================================
#ifndef GRAPH_H
#define GRAPH_H

#include <string>
#include "DynamicArray.h"
#include "SinglyLinkedList.h"

struct Edge {
    int  to;
    int  weight;
    bool blocked;   // corridor closed for maintenance (affects walking routes only)
};

// A full edge (u, v, w) - used for MST results and Kruskal's sorted edge list.
struct WeightedEdge {
    int u, v, w;
};

class Graph {
private:
    DynamicArray<std::string>             names;
    DynamicArray<bool>                    exitFlag;
    DynamicArray<SinglyLinkedList<Edge>>  adj;

    void dfsRec(int v, DynamicArray<bool>& visited, DynamicArray<int>& order) const;

public:
    static constexpr int INF = 1000000000;   // "infinity" = unreachable

    int  addLocation(const std::string& name, bool isExit = false);
    bool addEdge(int u, int v, int weight);
    bool setBlocked(int u, int v, bool blocked);
    bool hasEdge(int u, int v) const;

    int  findLocation(const std::string& name) const;       // case-insensitive, -1 if missing
    int  vertexCount() const { return names.size(); }
    int  edgeCount() const;
    const std::string& nameOf(int v) const { return names[v]; }
    bool isExit(int v) const { return exitFlag[v]; }
    const SinglyLinkedList<Edge>& neighbours(int v) const { return adj[v]; }

    // ---- traversals ----
    DynamicArray<int> bfsOrder(int src, DynamicArray<int>* levelOut = nullptr) const;
    DynamicArray<int> bfsPath(int src, int dst) const;               // empty if unreachable
    DynamicArray<int> dfsRecursiveOrder(int src) const;
    DynamicArray<int> dfsIterativeOrder(int src) const;
    DynamicArray<int> unreachableFrom(int src) const;               // via DFS

    // ---- shortest paths ----
    void dijkstra(int src, DynamicArray<int>& dist, DynamicArray<int>& parent) const;
    DynamicArray<int> shortestPath(int src, int dst, int& totalDistance) const;
    int  nearestExit(int src, DynamicArray<int>& path, int& distance) const;

    // ---- minimum spanning tree (uses ALL corridors, blocked or not) ----
    int  kruskalMST(DynamicArray<WeightedEdge>& chosen) const;      // returns total weight
    int  primMST(DynamicArray<WeightedEdge>& chosen) const;

    static DynamicArray<int> buildPath(const DynamicArray<int>& parent, int src, int dst);
    std::string pathToString(const DynamicArray<int>& path) const;
};

#endif
