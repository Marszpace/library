/**
 * Title: Rerooting (all-roots tree DP)
 * Description: Computes a subtree DP for every choice of root in O(n). The DP of a rooted
 *   tree at v is put_vertex(merge of put_edge(child DP, edge) over children, v).
 *     merge: associative and commutative, with identity e.
 *     put_edge(x, id): x is the DP of the part beyond the adjacency entry (to, id) of some
 *       vertex u (that part is rooted at `to`); returns its contribution to u.
 *     put_vertex(x, v): x is the merge of all contributions to v; returns v's DP.
 * Usage:
 *   vector<vector<pair<int, int>>> g(n);         // g[u] = {(v, id)}; ids may differ per direction
 *   // e.g. sum of distances to all vertices: T = {sum, count}
 *   auto res = rerooting<pair<ll, ll>>(g, {0, 0},
 *       [](auto a, auto b) { return pair{a.first + b.first, a.second + b.second}; },
 *       [&](auto x, int id) { return pair{x.first + x.second * w[id], x.second}; },
 *       [](auto x, int v) { return pair{x.first, x.second + 1}; });
 *   res[r];                                      // DP of the whole tree rooted at r
 * Complexity: O(n) calls of each function.
 */
#pragma once

template <class T, class Merge, class PutEdge, class PutVertex>
vector<T> rerooting(const vector<vector<pair<int, int>>>& g, const T& e, Merge merge, PutEdge put_edge,
                    PutVertex put_vertex) {
    int n = (int)g.size();
    if (n == 0) return {};
    vector<int> order = {0}, parent(n, -1), parent_id(n, -1);  // parent_id: id of (v, ...) in g[parent]
    vector<char> seen(n, false);
    seen[0] = true;
    for (int i = 0; i < n; i++) {
        int u = order[i];
        for (auto [v, id] : g[u]) {
            if (!seen[v]) seen[v] = true, parent[v] = u, parent_id[v] = id, order.push_back(v);
        }
    }
    // down[v]: DP of v's subtree (rooted at 0).
    vector<T> down(n, e), acc(n, e);
    for (int i = n - 1; i >= 0; i--) {
        int v = order[i];
        down[v] = put_vertex(acc[v], v);
        if (parent[v] != -1) acc[parent[v]] = merge(acc[parent[v]], put_edge(down[v], parent_id[v]));
    }
    // up[v]: DP of the tree minus v's subtree, rooted at parent[v].
    vector<T> up(n, e), res(n);
    for (int u : order) {
        // contributions of all neighbours of u, with prefix/suffix merges to leave one out
        int k = (int)g[u].size();
        vector<T> contrib(k);
        for (int i = 0; i < k; i++) {
            auto [v, id] = g[u][i];
            contrib[i] = put_edge(v == parent[u] ? up[u] : down[v], id);
        }
        vector<T> suffix(k + 1, e);
        for (int i = k - 1; i >= 0; i--) suffix[i] = merge(contrib[i], suffix[i + 1]);
        res[u] = put_vertex(suffix[0], u);
        T prefix = e;
        for (int i = 0; i < k; i++) {
            int v = g[u][i].first;
            if (v != parent[u]) up[v] = put_vertex(merge(prefix, suffix[i + 1]), u);
            prefix = merge(prefix, contrib[i]);
        }
    }
    return res;
}
