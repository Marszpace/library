/**
 * Title: LCA in O(1) (Euler Tour + Sparse Table)
 * Description: With vertices in DFS preorder, for tin[u] < tin[v] the LCA is the parent of
 *   the shallowest vertex among preorder positions (tin[u], tin[v]].
 * Usage:
 *   LcaRmq t(adj, root);                         // adj: undirected tree
 *   t.lca(u, v);  t.dist(u, v);  t.depth[v];  t.parent[v];  t.tin[v];
 * Complexity: build O(n log n); query O(1).
 */
#pragma once
#include "ds/sparse-table.h"

struct LcaRmq {
    struct Min {
        pair<int, int> operator()(const pair<int, int>& a, const pair<int, int>& b) const { return min(a, b); }
    };
    int n;
    vector<int> parent, depth, tin;
    SparseTable<pair<int, int>, Min> rmq;  // (depth, vertex) in preorder

    LcaRmq(const vector<vector<int>>& adj, int root = 0)
        : n((int)adj.size()), parent(n, -1), depth(n, 0), tin(n, -1), rmq(build(adj, root), Min()) {}

    int lca(int u, int v) const {
        if (u == v) return u;
        int a = tin[u], b = tin[v];
        if (a > b) swap(a, b);
        return parent[rmq.query(a + 1, b + 1).second];
    }
    int dist(int u, int v) const { return depth[u] + depth[v] - 2 * depth[lca(u, v)]; }

private:
    vector<pair<int, int>> build(const vector<vector<int>>& adj, int root) {
        vector<pair<int, int>> order;
        vector<int> stk = {root};
        tin[root] = 0;
        while (!stk.empty()) {  // stack DFS: a valid preorder
            int u = stk.back();
            stk.pop_back();
            tin[u] = (int)order.size();
            order.push_back({depth[u], u});
            for (int v : adj[u]) {
                if (v != parent[u]) parent[v] = u, depth[v] = depth[u] + 1, stk.push_back(v);
            }
        }
        return order;
    }
};
