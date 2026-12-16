/**
 * Title: Boruvka's MST with an Edge Oracle
 * Description: Minimum spanning forest when the edges are implicit (complete graphs with
 *   weights given by a formula, e.g. xor-MST). Each round asks the oracle, for every
 *   vertex, for its cheapest edge to a vertex of another component; the cheapest per
 *   component is added. The number of components at least halves every round.
 * Usage:
 *   // comp[v] in [0, k): current component of v. Return, for each vertex v, {w, to} with
 *   // comp[to] != comp[v] and w minimal, or {anything, -1} if v has no such edge.
 *   auto oracle = [&](const vector<int>& comp, int k) -> vector<pair<long long, int>> {...};
 *   auto [cost, tree] = boruvka<long long>(n, oracle);   // tree: (u, v) pairs
 * Complexity: O(log n) oracle calls plus O(n alpha(n)) per round.
 * Notes: Ties are fine: a cycle of chosen edges must have equal weights, and the DSU drops
 *   one of them. Typical oracle: remove the component's vertices from a structure (trie,
 *   segment tree), query each vertex, put them back.
 */
#pragma once
#include "ds/dsu.h"
#include <cassert>

template <class T, class F>
pair<T, vector<pair<int, int>>> boruvka(int n, F oracle) {
    DSU dsu(n);
    T cost = T(0);
    vector<pair<int, int>> tree;
    vector<int> comp(n);
    while (true) {
        // relabel components as 0..k-1
        vector<int> id(n, -1);
        int k = 0;
        for (int v = 0; v < n; v++) {
            int r = dsu.find(v);
            if (id[r] == -1) id[r] = k++;
            comp[v] = id[r];
        }
        if (k <= 1) break;
        vector<pair<T, int>> found = oracle(comp, k);
        assert((int)found.size() == n);
        vector<int> best(k, -1);  // vertex holding the component's cheapest edge
        for (int v = 0; v < n; v++) {
            if (found[v].second == -1) continue;
            assert(comp[found[v].second] != comp[v]);
            int& b = best[comp[v]];
            if (b == -1 || found[v].first < found[b].first) b = v;
        }
        bool merged = false;
        for (int c = 0; c < k; c++) {
            int v = best[c];
            if (v == -1) continue;
            auto [w, to] = found[v];
            if (dsu.unite(v, to)) cost += w, tree.push_back({v, to}), merged = true;
        }
        if (!merged) break;
    }
    return {cost, tree};
}
