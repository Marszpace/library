/**
 * Title: Centroid Decomposition
 * Description: Repeatedly removes a centroid (a vertex whose removal leaves components of
 *   size <= half), giving a centroid tree of depth O(log n). A callback runs once per
 *   centroid c, when c's component is exactly the vertices reachable from c through
 *   non-removed vertices; c itself is already marked removed.
 * Usage:
 *   CentroidDecomposition cd(adj, [&](int c, const vector<char>& removed) {
 *       for (int v : adj[c]) if (!removed[v]) { ... walk v's part, skipping removed ... }
 *   });
 *   cd.parent[c];  cd.level[c];  cd.root;        // the centroid tree (parent of root: -1)
 * Complexity: O(n log n) plus the callbacks (each vertex is in O(log n) components).
 */
#pragma once

struct CentroidDecomposition {
    int n, root = -1;
    vector<int> parent, level;

    template <class F>
    CentroidDecomposition(const vector<vector<int>>& adj, F process)
        : n((int)adj.size()), parent(n, -1), level(n, 0) {
        vector<char> removed(n, false);
        vector<int> sz(n), par(n);
        vector<pair<int, int>> todo;  // (any vertex of a component, its centroid parent)
        if (n > 0) todo.push_back({0, -1});
        while (!todo.empty()) {
            auto [start, cpar] = todo.back();
            todo.pop_back();
            // BFS the component, then subtree sizes in reverse order.
            vector<int> order = {start};
            par[start] = -1;
            for (int i = 0; i < (int)order.size(); i++) {
                int u = order[i];
                for (int v : adj[u]) {
                    if (v != par[u] && !removed[v]) par[v] = u, order.push_back(v);
                }
            }
            for (int i = (int)order.size() - 1; i >= 0; i--) {
                int u = order[i];
                sz[u] = 1;
                for (int v : adj[u]) {
                    if (v != par[u] && !removed[v]) sz[u] += sz[v];
                }
            }
            // Walk towards a child holding more than half until none does.
            int total = (int)order.size(), c = start;
            while (true) {
                int next = -1;
                for (int v : adj[c]) {
                    if (v != par[c] && !removed[v] && 2 * sz[v] > total) next = v;
                }
                if (next == -1) break;
                c = next;
            }
            removed[c] = true;
            parent[c] = cpar, level[c] = cpar == -1 ? 0 : level[cpar] + 1;
            if (cpar == -1) root = c;
            process(c, removed);
            for (int v : adj[c]) {
                if (!removed[v]) todo.push_back({v, c});
            }
        }
    }
};
