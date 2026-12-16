/**
 * Title: Kruskal Reconstruction Tree
 * Description: Runs Kruskal on edges sorted by weight; each union creates a new node whose
 *   children are the two merged components and whose weight is the edge weight. Leaves are
 *   the original vertices 0..n-1, internal nodes are n, n+1, ... Weights never decrease
 *   going up, so:
 *     - the minimax (bottleneck) edge weight between u and v = weight[lca(u, v)];
 *     - the vertices reachable from v using edges of weight <= w = the leaves under the
 *       highest ancestor of v with weight <= w.
 * Usage:
 *   KruskalTree<long long> kt(n, edges); // edges: vector<tuple<int, int, T>> (u, v, w)
 *   kt.size;  kt.parent[x];  kt.weight[x];  kt.child[x];  kt.roots;   // -1 = none
 *   LCA lca(kt.adjacency(), kt.roots[0]);   // when connected; one tree per root otherwise
 * Complexity: O(m log m).
 * Notes: for maximax use descending order: negate weights. Leaves have weight T().
 */
#pragma once
#include "ds/dsu.h"

template <class T>
struct KruskalTree {
    int n, size;
    vector<int> parent, roots;
    vector<T> weight;
    vector<array<int, 2>> child;

    KruskalTree(int n_, vector<tuple<int, int, T>> edges) : n(n_), size(n_) {
        auto by_weight = [](const auto& a, const auto& b) { return get<2>(a) < get<2>(b); };
        sort(edges.begin(), edges.end(), by_weight);
        parent.assign(2 * n, -1), weight.assign(2 * n, T()), child.assign(2 * n, {-1, -1});
        DSU dsu(n);
        vector<int> node(n);  // node[dsu root] = tree node of that component
        iota(node.begin(), node.end(), 0);
        for (auto& [u, v, w] : edges) {
            int a = dsu.find(u), b = dsu.find(v);
            if (a == b) continue;
            int x = size++;
            weight[x] = w, child[x] = {node[a], node[b]};
            parent[node[a]] = parent[node[b]] = x;
            dsu.unite(a, b);
            node[dsu.find(a)] = x;
        }
        parent.resize(size), weight.resize(size), child.resize(size);
        for (int x = 0; x < size; x++)
            if (parent[x] == -1) roots.push_back(x);
    }

    // Undirected adjacency of the forest (for LCA, HLD, Euler tour, ...).
    vector<vector<int>> adjacency() const {
        vector<vector<int>> adj(size);
        for (int x = 0; x < size; x++)
            if (parent[x] != -1) adj[x].push_back(parent[x]), adj[parent[x]].push_back(x);
        return adj;
    }
};
