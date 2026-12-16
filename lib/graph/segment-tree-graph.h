/**
 * Title: Segment Tree Graph (Range Edges)
 * Description: Directed weighted graph on vertices 0..n-1 with edges from every vertex of
 *   [l1, r1) to every vertex of [l2, r2), using O(log n) helper edges each. An "out" tree
 *   (parent -> children, weight 0) reaches whole target ranges and an "in" tree
 *   (children -> parent, weight 0) collects source ranges; a range-to-range edge goes
 *   through one extra node.
 * Usage:
 *   SegTreeGraph<long long> sg(n);
 *   sg.add_edge(u, v, w);                       // single edge u -> v
 *   sg.add_range_edge(l1, r1, l2, r2, w);       // all of [l1, r1) -> all of [l2, r2)
 *   vector<long long> d = sg.dijkstra(s);       // d[v] for v < n; INF = numeric max
 *   sg.g;                                       // raw adjacency (n vertices first) for BFS etc.
 * Complexity: O(log n) per edge (memory too); dijkstra O(N log N) with N = 3n + #range edges
 *   plus O(log n) per range edge.
 * Notes: Weights must be non-negative for dijkstra. Undirected: add both directions.
 */
#pragma once
#include <cassert>

template <class T>
struct SegTreeGraph {
    int n;
    vector<vector<pair<int, T>>> g;  // node ids: [0, n) vertices, then out tree, in tree, extra

    SegTreeGraph(int n_) : n(n_), g(3 * n_) {
        for (int i = 1; i < n; i++)
            for (int c : {2 * i, 2 * i + 1}) {
                g[out_id(i)].push_back({out_id(c), T(0)});
                g[in_id(c)].push_back({in_id(i), T(0)});
            }
    }
    // segment-tree position p in [1, 2n) -> node id; leaves are the vertices themselves
    int out_id(int p) const { return p >= n ? p - n : n + p; }
    int in_id(int p) const { return p >= n ? p - n : 2 * n + p; }

    void add_edge(int u, int v, T w) { g[u].push_back({v, w}); }

    void add_range_edge(int l1, int r1, int l2, int r2, T w) {
        assert(0 <= l1 && l1 <= r1 && r1 <= n && 0 <= l2 && l2 <= r2 && r2 <= n);
        if (l1 == r1 || l2 == r2) return;
        int mid = (int)g.size();
        g.emplace_back();
        for (int p : cover(l1, r1)) g[in_id(p)].push_back({mid, w});
        for (int p : cover(l2, r2)) g[mid].push_back({out_id(p), T(0)});
    }

    vector<int> cover(int l, int r) const {
        vector<int> ps;
        for (l += n, r += n; l < r; l >>= 1, r >>= 1) {
            if (l & 1) ps.push_back(l++);
            if (r & 1) ps.push_back(--r);
        }
        return ps;
    }

    vector<T> dijkstra(int s) const {
        const T INF = numeric_limits<T>::max();
        vector<T> dist(g.size(), INF);
        using Item = pair<T, int>;
        priority_queue<Item, vector<Item>, greater<Item>> pq;
        dist[s] = T(0), pq.push({T(0), s});
        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();
            if (d != dist[u]) continue;
            for (auto [v, w] : g[u])
                if (d + w < dist[v]) dist[v] = d + w, pq.push({dist[v], v});
        }
        dist.resize(n);
        return dist;
    }
};
