/**
 * Title: Gomory-Hu Tree (Gusfield)
 * Description: For an undirected graph with non-negative capacities, a tree on the same
 *   vertices such that the minimum u-v cut equals the smallest weight on the tree path
 *   from u to v. Gusfield's method: n - 1 max flow runs on the original graph, each between
 *   vertex i and its current tree parent, whose min cut side re-parents later vertices.
 * Usage:
 *   vector<tuple<int, int, long long>> edges;          // undirected (u, v, cap)
 *   auto tree = gomory_hu(n, edges);                   // n - 1 edges (i, parent, min cut)
 *   // min cut(u, v) = minimum weight on the tree path u ... v
 * Complexity: n - 1 runs of Dinic on the whole graph: O(n * maxflow).
 * Notes: Gives correct values for every pair (an equivalent flow tree). Any max flow
 *   with min_cut() works in place of Dinic.
 */
#pragma once
#include "flow/dinic.h"

template <class T>
vector<tuple<int, int, T>> gomory_hu(int n, const vector<tuple<int, int, T>>& edges) {
    vector<tuple<int, int, T>> tree;
    vector<int> par(n, 0);
    for (int i = 1; i < n; i++) {
        Dinic<T> mf(n);
        for (auto& [u, v, w] : edges) mf.add_edge(u, v, w, w);
        T cut = mf.max_flow(i, par[i]);
        vector<char> side = mf.min_cut();  // side[v]: v is on i's side
        tree.push_back({i, par[i], cut});
        for (int j = i + 1; j < n; j++)
            if (par[j] == par[i] && side[j]) par[j] = i;
    }
    return tree;
}
