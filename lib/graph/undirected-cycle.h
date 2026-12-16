/**
 * Title: Cycle in an Undirected Graph
 * Description: Finds any simple cycle as vertices and edge ids. Handles self-loops (a
 *   cycle of length 1) and parallel edges (length 2).
 * Usage:
 *   vector<pair<int, int>> edges;                // undirected (u, v), id = index
 *   auto [vs, es] = find_undirected_cycle(n, edges);   // es[i] joins vs[i], vs[(i+1) % k]
 *   // both empty if the graph is a forest
 * Complexity: O(n + m).
 */
#pragma once

pair<vector<int>, vector<int>> find_undirected_cycle(int n, const vector<pair<int, int>>& edges) {
    vector<vector<pair<int, int>>> adj(n);  // (neighbour, edge id)
    for (int i = 0; i < (int)edges.size(); i++) {
        auto [u, v] = edges[i];
        if (u == v) return {{u}, {i}};
        adj[u].push_back({v, i}), adj[v].push_back({u, i});
    }
    vector<int> depth(n, -1), par_edge(n, -1), par(n, -1);
    for (int root = 0; root < n; root++) {
        if (depth[root] != -1) continue;
        depth[root] = 0;
        vector<int> stk = {root};
        while (!stk.empty()) {  // stack-based search; the parent links form a spanning tree
            int u = stk.back();
            stk.pop_back();
            for (auto [v, e] : adj[u]) {
                if (e == par_edge[u]) continue;
                if (depth[v] == -1) {
                    depth[v] = depth[u] + 1, par[v] = u, par_edge[v] = e;
                    stk.push_back(v);
                } else {
                    // Non-tree edge e = (u, v): the tree paths from u and v to their lowest
                    // common ancestor, plus e, form a simple cycle.
                    vector<int> left = {u}, right = {v}, el, er;
                    int a = u, b = v;
                    while (a != b) {
                        if (depth[a] >= depth[b]) el.push_back(par_edge[a]), a = par[a], left.push_back(a);
                        else er.push_back(par_edge[b]), b = par[b], right.push_back(b);
                    }
                    // cycle: u ... a(=b) ... v, then edge e back to u
                    vector<int> vs = left, es = el;
                    for (int i = (int)right.size() - 2; i >= 0; i--) vs.push_back(right[i]);
                    for (int i = (int)er.size() - 1; i >= 0; i--) es.push_back(er[i]);
                    es.push_back(e);
                    return {vs, es};
                }
            }
        }
    }
    return {};
}
