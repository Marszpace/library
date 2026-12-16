/**
 * Title: Dijkstra's Algorithm
 * Description: Single-source shortest paths with non-negative edge weights, with a
 *   shortest-path tree for path recovery. Unreachable vertices get dist = INF.
 * Usage:
 *   vector<vector<pair<int, long long>>> g(n);   // g[u] = {(v, w), ...}
 *   auto sp = dijkstra(g, s);
 *   sp.dist[v];  sp.reachable(v);  sp.par[v];    // par = previous vertex, -1 for s / unreachable
 *   vector<int> p = sp.path(t);                  // s, ..., t (empty if unreachable)
 * Complexity: O((n + m) log m).
 * Notes: Negative weights: graph/bellman-ford.h; 0/1 weights: graph/bfs-01.h.
 */
#pragma once
#include <cassert>

template <class T>
struct ShortestPaths {
    static constexpr T INF = numeric_limits<T>::max();
    vector<T> dist;
    vector<int> par;
    bool reachable(int v) const { return dist[v] != INF; }
    vector<int> path(int t) const {
        if (!reachable(t)) return {};
        vector<int> p;
        for (int v = t; v != -1; v = par[v]) p.push_back(v);
        reverse(p.begin(), p.end());
        return p;
    }
};

template <class T>
ShortestPaths<T> dijkstra(const vector<vector<pair<int, T>>>& g, int s) {
    int n = (int)g.size();
    ShortestPaths<T> sp{vector<T>(n, ShortestPaths<T>::INF), vector<int>(n, -1)};
    using Item = pair<T, int>;
    priority_queue<Item, vector<Item>, greater<Item>> pq;
    sp.dist[s] = T(0);
    pq.push({T(0), s});
    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d != sp.dist[u]) continue;  // stale entry
        for (auto& [v, w] : g[u]) {
            assert(w >= T(0));
            if (d + w < sp.dist[v]) {
                sp.dist[v] = d + w, sp.par[v] = u;
                pq.push({sp.dist[v], v});
            }
        }
    }
    return sp;
}
