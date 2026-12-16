/**
 * Title: LCA by Binary Lifting
 * Description: up[k][v] = 2^k-th ancestor of v. Gives LCA, distances, k-th ancestors and
 *   the k-th vertex on a path.
 * Usage:
 *   vector<vector<int>> adj(n);                  // undirected tree
 *   LCA t(adj, root);
 *   t.lca(u, v);  t.dist(u, v);  t.depth[v];  t.parent(v);   // parent of root: -1
 *   t.kth_ancestor(v, k);                        // -1 if k > depth[v]
 *   t.jump(u, v, k);                             // k-th vertex on the path u -> v (0 = u), -1 if k > dist
 * Complexity: build O(n log n); each query O(log n).
 * Notes: For O(1) LCA use tree/lca-rmq.h; tree/hld.h also answers these in O(log n).
 */
#pragma once

struct LCA {
    int n, log = 1;
    vector<int> depth;
    vector<vector<int>> up;  // up[k][root] = root

    LCA(const vector<vector<int>>& adj, int root = 0) : n((int)adj.size()), depth(n, -1) {
        while ((1 << log) < n) log++;
        up.assign(log, vector<int>(n, root));
        vector<int> order = {root};  // BFS order
        depth[root] = 0;
        for (int i = 0; i < (int)order.size(); i++) {
            int u = order[i];
            for (int v : adj[u]) {
                if (depth[v] == -1) depth[v] = depth[u] + 1, up[0][v] = u, order.push_back(v);
            }
        }
        for (int k = 1; k < log; k++) {
            for (int v = 0; v < n; v++) up[k][v] = up[k - 1][up[k - 1][v]];
        }
    }

    int parent(int v) const { return depth[v] == 0 ? -1 : up[0][v]; }

    int kth_ancestor(int v, int k) const {
        if (k < 0 || k > depth[v]) return -1;
        for (int i = 0; k > 0; i++, k >>= 1) {
            if (k & 1) v = up[i][v];
        }
        return v;
    }

    int lca(int u, int v) const {
        if (depth[u] < depth[v]) swap(u, v);
        u = kth_ancestor(u, depth[u] - depth[v]);
        if (u == v) return u;
        for (int k = log - 1; k >= 0; k--) {  // climb while the ancestors still differ
            if (up[k][u] != up[k][v]) u = up[k][u], v = up[k][v];
        }
        return up[0][u];
    }

    int dist(int u, int v) const { return depth[u] + depth[v] - 2 * depth[lca(u, v)]; }

    int jump(int u, int v, int k) const {
        int w = lca(u, v), du = depth[u] - depth[w], dv = depth[v] - depth[w];
        if (k < 0 || k > du + dv) return -1;
        return k <= du ? kth_ancestor(u, k) : kth_ancestor(v, du + dv - k);
    }
};
