// ============================================================================
//  Graph.cpp  -  implementations of the hotel-map algorithms
// ============================================================================
#include "Graph.h"
#include "Queue.h"
#include "Stack.h"
#include "Heap.h"
#include "Sorting.h"
#include "Utils.h"

// ----------------------------------------------------------------------------
//  Building the graph
// ----------------------------------------------------------------------------
int Graph::addLocation(const std::string& name, bool isExitPoint) {
    names.push_back(name);
    exitFlag.push_back(isExitPoint);
    adj.push_back(SinglyLinkedList<Edge>());
    return names.size() - 1;
}

bool Graph::hasEdge(int u, int v) const {
    bool found = false;
    adj[u].forEach([&](const Edge& e) { if (e.to == v) found = true; });
    return found;
}

// Undirected: a walkway can be walked both ways, so store it in BOTH lists.
bool Graph::addEdge(int u, int v, int weight) {
    if (u < 0 || v < 0 || u >= vertexCount() || v >= vertexCount() || u == v) return false;
    if (weight <= 0 || hasEdge(u, v)) return false;
    adj[u].pushBack(Edge{v, weight, false});
    adj[v].pushBack(Edge{u, weight, false});
    return true;
}

bool Graph::setBlocked(int u, int v, bool blocked) {
    if (u < 0 || v < 0 || u >= vertexCount() || v >= vertexCount()) return false;
    Edge* a = adj[u].findFirst([&](const Edge& e) { return e.to == v; });
    Edge* b = adj[v].findFirst([&](const Edge& e) { return e.to == u; });
    if (!a || !b) return false;
    a->blocked = blocked;
    b->blocked = blocked;
    return true;
}

int Graph::edgeCount() const {
    int total = 0;
    for (int v = 0; v < vertexCount(); v++) total += adj[v].size();
    return total / 2;    // every undirected edge was stored twice
}

// Linear search over location names (only ~30 places; a name has no useful order).
int Graph::findLocation(const std::string& name) const {
    std::string target = Utils::toLower(Utils::trim(name));
    for (int i = 0; i < names.size(); i++)
        if (Utils::toLower(names[i]) == target) return i;
    return -1;
}

// ----------------------------------------------------------------------------
//  BFS - explores in "rings": all places 1 step away, then 2 steps, ...
//  Therefore the first time BFS reaches a place, it used the fewest steps.
// ----------------------------------------------------------------------------
DynamicArray<int> Graph::bfsOrder(int src, DynamicArray<int>* levelOut) const {
    DynamicArray<int> order;
    DynamicArray<bool> visited;
    DynamicArray<int> level;
    for (int i = 0; i < vertexCount(); i++) { visited.push_back(false); level.push_back(-1); }

    LinkedQueue<int> q;
    visited[src] = true; level[src] = 0;
    q.enqueue(src);
    while (!q.empty()) {
        int v = q.dequeue();
        order.push_back(v);
        adj[v].forEach([&](const Edge& e) {
            if (!e.blocked && !visited[e.to]) {
                visited[e.to] = true;          // mark when ENQUEUED, so nobody is queued twice
                level[e.to] = level[v] + 1;
                q.enqueue(e.to);
            }
        });
    }
    if (levelOut) *levelOut = level;
    return order;
}

DynamicArray<int> Graph::bfsPath(int src, int dst) const {
    DynamicArray<int> parent;
    DynamicArray<bool> visited;
    for (int i = 0; i < vertexCount(); i++) { parent.push_back(-1); visited.push_back(false); }

    LinkedQueue<int> q;
    visited[src] = true;
    q.enqueue(src);
    while (!q.empty()) {
        int v = q.dequeue();
        if (v == dst) break;                   // reached: stop early
        adj[v].forEach([&](const Edge& e) {
            if (!e.blocked && !visited[e.to]) {
                visited[e.to] = true;
                parent[e.to] = v;
                q.enqueue(e.to);
            }
        });
    }
    if (!visited[dst]) return DynamicArray<int>();
    return buildPath(parent, src, dst);
}

// ----------------------------------------------------------------------------
//  DFS - go as deep as possible down one corridor, then back up (backtrack).
// ----------------------------------------------------------------------------
void Graph::dfsRec(int v, DynamicArray<bool>& visited, DynamicArray<int>& order) const {
    visited[v] = true;
    order.push_back(v);
    adj[v].forEach([&](const Edge& e) {
        if (!e.blocked && !visited[e.to]) dfsRec(e.to, visited, order);   // RECURSION
    });
}

DynamicArray<int> Graph::dfsRecursiveOrder(int src) const {
    DynamicArray<bool> visited;
    for (int i = 0; i < vertexCount(); i++) visited.push_back(false);
    DynamicArray<int> order;
    dfsRec(src, visited, order);
    return order;
}

// Same idea with an explicit Stack instead of the call stack. Neighbours are
// pushed in reverse so the visiting order matches the recursive version.
DynamicArray<int> Graph::dfsIterativeOrder(int src) const {
    DynamicArray<bool> visited;
    for (int i = 0; i < vertexCount(); i++) visited.push_back(false);
    DynamicArray<int> order;
    Stack<int> st;
    st.push(src);
    while (!st.empty()) {
        int v = st.pop();
        if (visited[v]) continue;
        visited[v] = true;
        order.push_back(v);
        DynamicArray<int> nbrs;
        adj[v].forEach([&](const Edge& e) { if (!e.blocked && !visited[e.to]) nbrs.push_back(e.to); });
        for (int i = nbrs.size() - 1; i >= 0; i--) st.push(nbrs[i]);
    }
    return order;
}

DynamicArray<int> Graph::unreachableFrom(int src) const {
    DynamicArray<bool> visited;
    for (int i = 0; i < vertexCount(); i++) visited.push_back(false);
    DynamicArray<int> order;
    dfsRec(src, visited, order);
    DynamicArray<int> missing;
    for (int i = 0; i < vertexCount(); i++) if (!visited[i]) missing.push_back(i);
    return missing;
}

// ----------------------------------------------------------------------------
//  Dijkstra - always expand the CLOSEST place not yet finalised (min-heap).
//  Lazy deletion: a place may sit in the heap several times; stale entries
//  (with a distance larger than the best known) are skipped when popped.
// ----------------------------------------------------------------------------
namespace {
struct DistEntry { int dist; int vertex; };
struct CloserFirst {
    bool operator()(const DistEntry& a, const DistEntry& b) const { return a.dist < b.dist; }
};
}

void Graph::dijkstra(int src, DynamicArray<int>& dist, DynamicArray<int>& parent) const {
    dist.clear(); parent.clear();
    DynamicArray<bool> done;
    for (int i = 0; i < vertexCount(); i++) { dist.push_back(INF); parent.push_back(-1); done.push_back(false); }

    Heap<DistEntry, CloserFirst> pq;      // MIN-heap on distance
    dist[src] = 0;
    pq.push(DistEntry{0, src});
    while (!pq.empty()) {
        DistEntry cur = pq.pop();
        int u = cur.vertex;
        if (done[u] || cur.dist > dist[u]) continue;     // stale entry
        done[u] = true;                                  // u's distance is now final
        adj[u].forEach([&](const Edge& e) {
            if (e.blocked) return;
            int candidate = dist[u] + e.weight;
            if (candidate < dist[e.to]) {                // RELAXATION: found a shorter way
                dist[e.to] = candidate;
                parent[e.to] = u;
                pq.push(DistEntry{candidate, e.to});
            }
        });
    }
}

DynamicArray<int> Graph::shortestPath(int src, int dst, int& totalDistance) const {
    DynamicArray<int> dist, parent;
    dijkstra(src, dist, parent);
    totalDistance = dist[dst];
    if (dist[dst] == INF) return DynamicArray<int>();
    return buildPath(parent, src, dst);
}

// One Dijkstra run gives distances to ALL places; pick the closest exit.
int Graph::nearestExit(int src, DynamicArray<int>& path, int& distance) const {
    DynamicArray<int> dist, parent;
    dijkstra(src, dist, parent);
    int best = -1;
    for (int v = 0; v < vertexCount(); v++)
        if (exitFlag[v] && dist[v] != INF && (best == -1 || dist[v] < dist[best])) best = v;
    if (best == -1) { path.clear(); distance = INF; return -1; }
    distance = dist[best];
    path = buildPath(parent, src, best);
    return best;
}

// parent[] links point BACKWARDS (dst -> ... -> src). A Stack flips them.
DynamicArray<int> Graph::buildPath(const DynamicArray<int>& parent, int src, int dst) {
    Stack<int> st;
    for (int v = dst; v != -1; v = parent[v]) {
        st.push(v);
        if (v == src) break;
    }
    DynamicArray<int> path;
    while (!st.empty()) path.push_back(st.pop());
    return path;
}

std::string Graph::pathToString(const DynamicArray<int>& path) const {
    std::string s;
    for (int i = 0; i < path.size(); i++) {
        if (i) s += " -> ";
        s += names[path[i]];
    }
    return s;
}

// ----------------------------------------------------------------------------
//  Kruskal - sort all corridors shortest-first; take a corridor unless it
//  would close a loop. "Would it close a loop?" is answered by Union-Find.
// ----------------------------------------------------------------------------
namespace {
struct UnionFind {
    DynamicArray<int> parent, rnk;
    explicit UnionFind(int n) { for (int i = 0; i < n; i++) { parent.push_back(i); rnk.push_back(0); } }
    // RECURSIVE find with path compression: everyone on the way now points to the root.
    int find(int x) {
        if (parent[x] == x) return x;
        parent[x] = find(parent[x]);
        return parent[x];
    }
    bool unite(int a, int b) {
        int ra = find(a), rb = find(b);
        if (ra == rb) return false;                       // same group -> would form a cycle
        if (rnk[ra] < rnk[rb]) { int t = ra; ra = rb; rb = t; }
        parent[rb] = ra;                                  // union by rank keeps trees flat
        if (rnk[ra] == rnk[rb]) rnk[ra]++;
        return true;
    }
};
}

int Graph::kruskalMST(DynamicArray<WeightedEdge>& chosen) const {
    chosen.clear();
    DynamicArray<WeightedEdge> edges;
    for (int u = 0; u < vertexCount(); u++)
        adj[u].forEach([&](const Edge& e) { if (u < e.to) edges.push_back(WeightedEdge{u, e.to, e.weight}); });

    // Our own merge sort, shortest corridor first (ties: by endpoints, for a deterministic result).
    Sorting::mergeSort(edges, [](const WeightedEdge& a, const WeightedEdge& b) {
        if (a.w != b.w) return a.w < b.w;
        if (a.u != b.u) return a.u < b.u;
        return a.v < b.v;
    });

    UnionFind uf(vertexCount());
    int total = 0;
    for (int i = 0; i < edges.size() && chosen.size() < vertexCount() - 1; i++) {
        if (uf.unite(edges[i].u, edges[i].v)) {
            chosen.push_back(edges[i]);
            total += edges[i].w;
        }
    }
    return total;
}

// ----------------------------------------------------------------------------
//  Prim - grow ONE tree from the Lobby; always add the cheapest corridor
//  that reaches a new place (min-heap of candidate corridors).
// ----------------------------------------------------------------------------
namespace {
struct EdgeCheaper {
    bool operator()(const WeightedEdge& a, const WeightedEdge& b) const {
        if (a.w != b.w) return a.w < b.w;
        return a.v < b.v;
    }
};
}

int Graph::primMST(DynamicArray<WeightedEdge>& chosen) const {
    chosen.clear();
    if (vertexCount() == 0) return 0;
    DynamicArray<bool> inTree;
    for (int i = 0; i < vertexCount(); i++) inTree.push_back(false);

    Heap<WeightedEdge, EdgeCheaper> pq;
    int total = 0;
    // Loop over start points so a disconnected map still gets a spanning FOREST.
    for (int start = 0; start < vertexCount(); start++) {
        if (inTree[start]) continue;
        inTree[start] = true;
        adj[start].forEach([&](const Edge& e) { pq.push(WeightedEdge{start, e.to, e.weight}); });
        while (!pq.empty()) {
            WeightedEdge best = pq.pop();
            if (inTree[best.v]) continue;                 // both ends already in tree -> would be a loop
            inTree[best.v] = true;
            chosen.push_back(best);
            total += best.w;
            adj[best.v].forEach([&](const Edge& e) {
                if (!inTree[e.to]) pq.push(WeightedEdge{best.v, e.to, e.weight});
            });
        }
    }
    return total;
}
