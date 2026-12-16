/**
 * Title: Euler Tour (preorder numbering)
 * Description: DFS preorder positions: the subtree of v is the range [tin[v], tout[v]).
 *   Put a Fenwick / segment tree over positions for subtree updates and queries.
 *   Root-path sums: add x at tin[v] and -x at tout[v] (an array of size n + 1); then the sum
 *   of the values on the path root -> v is the prefix sum over [0, tin[v] + 1).
 * Usage:
 *   EulerTour et(adj, root);              // adj: undirected tree
 *   et.tin[v];  et.tout[v];  et.order[i]; // order[tin[v]] = v
 *   et.parent[v];  et.depth[v];  et.is_ancestor(u, v);   // u on the path root -> v
 * Complexity: O(n).
 * Notes: children are visited in adjacency-list order. Vertices not reachable from root
 *   keep tin = -1.
 */
#pragma once

struct EulerTour {
    int n;
    vector<int> tin, tout, order, parent, depth;

    EulerTour(const vector<vector<int>>& adj, int root = 0)
        : n((int)adj.size()), tin(n, -1), tout(n, -1), parent(n, -1), depth(n, 0) {
        vector<pair<int, int>> stk = {{root, 0}};  // (vertex, next adjacency index)
        tin[root] = 0, order.push_back(root);
        while (!stk.empty()) {
            auto& [v, i] = stk.back();
            if (i == (int)adj[v].size()) {
                tout[v] = (int)order.size();
                stk.pop_back();
                continue;
            }
            int c = adj[v][i++];
            if (c == parent[v]) continue;
            parent[c] = v, depth[c] = depth[v] + 1;
            tin[c] = (int)order.size(), order.push_back(c);
            stk.push_back({c, 0});
        }
    }

    bool is_ancestor(int u, int v) const { return tin[u] <= tin[v] && tin[v] < tout[u]; }
};
