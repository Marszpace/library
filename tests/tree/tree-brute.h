// Brute-force helpers for tree tests: parent/depth by BFS and explicit paths.
#pragma once
#include "test-utils.h"

struct BruteTree {
    int n;
    vector<vector<int>> adj;
    vector<int> par, dep;
    BruteTree(int n_, const vector<pair<int, int>>& edges, int root) : n(n_), adj(n_), par(n_, -1), dep(n_, 0) {
        for (auto [u, v] : edges) adj[u].push_back(v), adj[v].push_back(u);
        vector<int> q = {root};
        vector<char> vis(n, false);
        vis[root] = true;
        for (int i = 0; i < (int)q.size(); i++)
            for (int v : adj[q[i]])
                if (!vis[v]) vis[v] = true, par[v] = q[i], dep[v] = dep[q[i]] + 1, q.push_back(v);
    }
    int lca(int u, int v) const {
        while (u != v) {
            if (dep[u] < dep[v]) swap(u, v);
            u = par[u];
        }
        return u;
    }
    vector<int> path(int u, int v) const {  // u, ..., v
        int w = lca(u, v);
        vector<int> a, b;
        for (int x = u; x != w; x = par[x]) a.push_back(x);
        for (int x = v; x != w; x = par[x]) b.push_back(x);
        a.push_back(w);
        a.insert(a.end(), b.rbegin(), b.rend());
        return a;
    }
    bool in_subtree(int v, int root_of_subtree) const {
        for (int x = v; x != -1; x = par[x])
            if (x == root_of_subtree) return true;
        return false;
    }
};
