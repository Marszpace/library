/**
 * Title: Bellman-Ford
 * Description: Single-source shortest paths with negative weights. Vertices whose distance
 *   is unbounded below (reachable from a negative cycle reachable from s) get -INF.
 *   find_negative_cycle returns some negative cycle anywhere in the graph.
 * Usage:
 *   vector<tuple<int, int, long long>> edges;    // directed (u, v, w)
 *   auto bf = bellman_ford(n, edges, s);
 *   bf.dist[v];                                  // INF unreachable, -INF unbounded
 *   bf.path(t);                                  // s, ..., t when dist[t] is finite
 *   vector<int> cyc = find_negative_cycle(n, edges);   // v0, v1, ..., v_{k-1} (edge v_{k-1} -> v0); {} if none
 * Complexity: O(nm).
 * Notes: Difference constraints x_v - x_u <= w: add edge (u, v, w) and run from a virtual
 *   source with 0-edges to all vertices (or start with all dist = 0); a negative cycle means
 *   infeasible, otherwise x = dist is a solution. Weights must keep sums within T.
 */
#pragma once

template <class T>
struct BellmanFord {
    static constexpr T INF = numeric_limits<T>::max(), NEG_INF = numeric_limits<T>::lowest();
    vector<T> dist;
    vector<int> par;
    vector<int> path(int t) const {
        if (dist[t] == INF || dist[t] == NEG_INF) return {};
        vector<int> p;
        for (int v = t; v != -1; v = par[v]) p.push_back(v);
        reverse(p.begin(), p.end());
        return p;
    }
};

template <class T>
BellmanFord<T> bellman_ford(int n, const vector<tuple<int, int, T>>& edges, int s) {
    using BF = BellmanFord<T>;
    BF bf{vector<T>(n, BF::INF), vector<int>(n, -1)};
    bf.dist[s] = T(0);
    // n - 1 rounds settle every shortest path; vertices still improving in the next n rounds
    // are affected by a negative cycle, and -INF spreads along edges.
    for (int round = 0; round < 2 * n; round++) {
        bool changed = false;
        for (auto& [u, v, w] : edges) {
            if (bf.dist[u] == BF::INF) continue;
            T nd = bf.dist[u] == BF::NEG_INF ? BF::NEG_INF : bf.dist[u] + w;
            if (nd < bf.dist[v]) {
                bf.dist[v] = round >= n - 1 ? BF::NEG_INF : nd;
                bf.par[v] = u;
                changed = true;
            }
        }
        if (!changed) break;
    }
    return bf;
}

template <class T>
vector<int> find_negative_cycle(int n, const vector<tuple<int, int, T>>& edges) {
    vector<T> dist(n, T(0));  // as if a virtual source had 0-edges to every vertex
    vector<int> par(n, -1);
    int last = -1;
    for (int round = 0; round < n; round++) {
        last = -1;
        for (auto& [u, v, w] : edges) {
            if (dist[u] + w < dist[v]) dist[v] = dist[u] + w, par[v] = u, last = v;
        }
        if (last == -1) return {};
    }
    // Still relaxing after n rounds: walking n parent steps lands on the cycle.
    for (int i = 0; i < n; i++) last = par[last];
    vector<int> cyc;
    for (int v = last;; v = par[v]) {
        cyc.push_back(v);
        if (v == last && cyc.size() > 1) break;
    }
    cyc.pop_back();
    reverse(cyc.begin(), cyc.end());
    return cyc;
}
