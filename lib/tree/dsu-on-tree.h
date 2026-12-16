/**
 * Title: DSU on Tree (small-to-large, "sack")
 * Description: Calls answer(v) for every vertex v at a moment when the structure maintained
 *   by add / remove holds exactly the vertices of v's subtree. The heavy child's contents
 *   are kept; light subtrees are re-added, so each vertex is added O(log n) times.
 * Usage:
 *   dsu_on_tree(adj, root,
 *               [&](int v) { cnt[color[v]]++; ... },   // add v
 *               [&](int v) { cnt[color[v]]--; ... },   // remove v
 *               [&](int v) { ans[v] = ...; });         // structure = subtree(v)
 * Complexity: O(n log n) add / remove calls.
 * Notes: recursive (depth = tree height); the structure is empty again at the end.
 */
#pragma once

template <class Add, class Remove, class Answer>
void dsu_on_tree(const vector<vector<int>>& adj, int root, Add add, Remove remove, Answer answer) {
    int n = (int)adj.size();
    vector<int> parent(n, -1), order = {root}, sz(n, 1), heavy(n, -1), tin(n), by_tin;
    for (int i = 0; i < (int)order.size(); i++)
        for (int c : adj[order[i]])
            if (c != parent[order[i]]) parent[c] = order[i], order.push_back(c);
    for (int i = (int)order.size() - 1; i > 0; i--) {
        int v = order[i], p = parent[v];
        sz[p] += sz[v];
        if (heavy[p] == -1 || sz[v] > sz[heavy[p]]) heavy[p] = v;
    }
    auto number = [&](auto&& self, int v) -> void {  // preorder: subtree(v) = [tin, tin + sz)
        tin[v] = (int)by_tin.size(), by_tin.push_back(v);
        for (int c : adj[v])
            if (c != parent[v]) self(self, c);
    };
    number(number, root);
    auto solve_rec = [&](auto&& self, int v, bool keep) -> void {
        for (int c : adj[v])
            if (c != parent[v] && c != heavy[v]) self(self, c, false);
        if (heavy[v] != -1) self(self, heavy[v], true);
        for (int c : adj[v])
            if (c != parent[v] && c != heavy[v])
                for (int i = tin[c]; i < tin[c] + sz[c]; i++) add(by_tin[i]);
        add(v);
        answer(v);
        if (!keep)
            for (int i = tin[v]; i < tin[v] + sz[v]; i++) remove(by_tin[i]);
    };
    solve_rec(solve_rec, root, false);
}
