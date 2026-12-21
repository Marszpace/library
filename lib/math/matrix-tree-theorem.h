/**
 * Title: Matrix-Tree Theorem (counting spanning trees)
 * Description: Number of spanning trees of an undirected multigraph, and of spanning
 *   arborescences of a directed multigraph rooted at r (every vertex reachable from r),
 *   as the determinant of a Laplacian with the root's row and column removed.
 *   Parallel edges count separately; self-loops are ignored.
 * Usage:
 *   vector<pair<int, int>> edges;            // 0-based endpoints; for directed: u -> v
 *   mint t = count_spanning_trees<mint>(n, edges);
 *   mint s = count_arborescences<mint>(n, edges, root);   // out-trees from root
 * Complexity: O(n^3 + |E|).
 * Notes: For weighted counts (sum over trees of the product of weights) add the weight
 *   instead of 1 when building the Laplacian. For in-trees (all vertices reach r)
 *   reverse the edges. With a composite modulus build the Laplacian over long long and
 *   use determinant_any_mod.
 */
#pragma once
#include "math/gauss-mod.h"
#include <cassert>

template <class T>
T count_spanning_trees(int n, const vector<pair<int, int>>& edges) {
    assert(n >= 1);
    vector<vector<T>> lap(n - 1, vector<T>(n - 1, T(0)));  // vertex n - 1 removed
    for (auto [u, v] : edges) {
        if (u == v) continue;
        if (u < n - 1) lap[u][u] += 1;
        if (v < n - 1) lap[v][v] += 1;
        if (u < n - 1 && v < n - 1) lap[u][v] -= 1, lap[v][u] -= 1;
    }
    return determinant(lap);
}

template <class T>
T count_arborescences(int n, const vector<pair<int, int>>& edges, int root) {
    assert(0 <= root && root < n);
    auto id = [&](int v) { return v < root ? v : v - 1; };  // index with root removed
    vector<vector<T>> lap(n - 1, vector<T>(n - 1, T(0)));  // in-degree Laplacian
    for (auto [u, v] : edges) {
        if (u == v || v == root) continue;
        lap[id(v)][id(v)] += 1;
        if (u != root) lap[id(u)][id(v)] -= 1;
    }
    return determinant(lap);
}
