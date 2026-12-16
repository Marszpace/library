/**
 * Title: Heavy-Light Decomposition
 * Description: Positions vertices so every heavy chain and every subtree is a contiguous
 *   range; a path splits into O(log n) ranges. Put a segment tree / Fenwick over positions.
 * Usage:
 *   HLD h(adj, root);                            // adj: undirected tree
 *   st.set(h.pos[v], value_of_v);                // vertex v lives at position pos[v]
 *   for (auto [l, r, up] : h.path(u, v)) ...     // ranges [l, r) covering the path, in order
 *   //   from u to v; up = true: traversed from r - 1 down to l (towards the root)
 *   h.path(u, v, true);                          // edges only: edge (p, c) lives at pos[c]
 *   auto [l, r] = h.subtree(v);                  // subtree of v = [l, r)
 *   h.lca(u, v);  h.dist(u, v);  h.kth_ancestor(v, k);  h.jump(u, v, k);   // as tree/lca.h
 * Complexity: build O(n); path O(log n) ranges; lca, kth_ancestor, jump O(log n).
 * Notes: For a non-commutative fold, fold each range in its direction: an up range needs the
 *   reversed product (keep both orders in the segment tree node).
 */
#pragma once

struct HLD {
    int n;
    vector<int> parent, depth, sz, heavy, head, pos, vertex_at;

    HLD(const vector<vector<int>>& adj, int root = 0)
        : n((int)adj.size()), parent(n, -1), depth(n, 0), sz(n, 1), heavy(n, -1), head(n), pos(n), vertex_at(n) {
        vector<int> order = {root};  // BFS order
        for (int i = 0; i < (int)order.size(); i++) {
            int u = order[i];
            for (int v : adj[u]) {
                if (v != parent[u]) parent[v] = u, depth[v] = depth[u] + 1, order.push_back(v);
            }
        }
        for (int i = n - 1; i > 0; i--) {
            int v = order[i], p = parent[v];
            sz[p] += sz[v];
            if (heavy[p] == -1 || sz[v] > sz[heavy[p]]) heavy[p] = v;
        }
        // Stack DFS that visits the heavy child right after its parent.
        vector<int> stk = {root};
        head[root] = root;
        int cur = 0;
        while (!stk.empty()) {
            int u = stk.back();
            stk.pop_back();
            pos[u] = cur, vertex_at[cur] = u, cur++;
            for (int v : adj[u]) {
                if (v != parent[u] && v != heavy[u]) head[v] = v, stk.push_back(v);
            }
            if (heavy[u] != -1) head[heavy[u]] = head[u], stk.push_back(heavy[u]);
        }
    }

    pair<int, int> subtree(int v) const { return {pos[v], pos[v] + sz[v]}; }

    int lca(int u, int v) const {
        while (head[u] != head[v]) {
            if (depth[head[u]] > depth[head[v]]) u = parent[head[u]];
            else v = parent[head[v]];
        }
        return depth[u] < depth[v] ? u : v;
    }
    int dist(int u, int v) const { return depth[u] + depth[v] - 2 * depth[lca(u, v)]; }

    int kth_ancestor(int v, int k) const {
        if (k < 0 || k > depth[v]) return -1;
        while (depth[v] - depth[head[v]] < k) {
            k -= depth[v] - depth[head[v]] + 1;
            v = parent[head[v]];
        }
        return vertex_at[pos[v] - k];
    }
    int jump(int u, int v, int k) const {
        int w = lca(u, v), du = depth[u] - depth[w], dv = depth[v] - depth[w];
        if (k < 0 || k > du + dv) return -1;
        return k <= du ? kth_ancestor(u, k) : kth_ancestor(v, du + dv - k);
    }

    vector<tuple<int, int, bool>> path(int u, int v, bool edges = false) const {
        vector<tuple<int, int, bool>> up_part, down_part;
        while (head[u] != head[v]) {
            if (depth[head[u]] >= depth[head[v]]) {
                up_part.push_back({pos[head[u]], pos[u] + 1, true});
                u = parent[head[u]];
            } else {
                down_part.push_back({pos[head[v]], pos[v] + 1, false});
                v = parent[head[v]];
            }
        }
        // Same chain now; the shallower of u, v is the LCA (skipped for edges).
        if (depth[u] >= depth[v]) {
            if (pos[v] + edges < pos[u] + 1) up_part.push_back({pos[v] + edges, pos[u] + 1, true});
        } else {
            down_part.push_back({pos[u] + edges, pos[v] + 1, false});
        }
        up_part.insert(up_part.end(), down_part.rbegin(), down_part.rend());
        return up_part;
    }
};
