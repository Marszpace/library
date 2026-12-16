/**
 * Title: Minimum Spanning Tree (Kruskal, Prim)
 * Description: kruskal returns the weight and edge ids of a minimum spanning forest.
 *   prim_dense is the O(n^2) version for dense graphs given as a matrix.
 * Usage:
 *   vector<tuple<int, int, long long>> edges;    // undirected (u, v, w)
 *   auto [cost, ids] = kruskal(n, edges);        // ids.size() == n - #components
 *   vector<vector<long long>> w(n, vector<long long>(n, INF));   // INF = no edge
 *   auto [cost2, par] = prim_dense(w);           // par[v]: tree neighbour of v (-1 for roots)
 * Complexity: kruskal O(m log m); prim_dense O(n^2).
 * Notes: Both work on disconnected graphs (forest). Max spanning tree: negate weights.
 */
#pragma once
#include "ds/dsu.h"

template <class T>
pair<T, vector<int>> kruskal(int n, const vector<tuple<int, int, T>>& edges) {
    vector<int> order(edges.size());
    iota(order.begin(), order.end(), 0);
    sort(order.begin(), order.end(), [&](int a, int b) { return get<2>(edges[a]) < get<2>(edges[b]); });
    DSU dsu(n);
    T cost = T(0);
    vector<int> ids;
    for (int i : order) {
        auto& [u, v, w] = edges[i];
        if (dsu.unite(u, v)) cost += w, ids.push_back(i);
    }
    return {cost, ids};
}

template <class T>
pair<T, vector<int>> prim_dense(const vector<vector<T>>& w) {
    const T INF = numeric_limits<T>::max();
    int n = (int)w.size();
    vector<T> best(n, INF);  // cheapest edge from the tree to v
    vector<int> par(n, -1);
    vector<char> in_tree(n, false);
    T cost = T(0);
    for (int it = 0; it < n; it++) {
        int u = -1;
        for (int v = 0; v < n; v++) {
            if (!in_tree[v] && (u == -1 || best[v] < best[u])) u = v;
        }
        in_tree[u] = true;
        if (best[u] != INF) cost += best[u];  // INF: u starts a new component
        for (int v = 0; v < n; v++) {
            if (!in_tree[v] && w[u][v] < best[v]) best[v] = w[u][v], par[v] = u;
        }
    }
    return {cost, par};
}
