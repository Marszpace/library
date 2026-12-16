/**
 * Title: Low-Link: Bridges, Articulation Points, 2-Edge-Connected Components
 * Description: DFS order and low-link values of an undirected graph (multi-edges and
 *   self-loops allowed). A bridge is an edge whose removal disconnects its endpoints; an
 *   articulation point is a vertex whose removal increases the number of components.
 * Usage:
 *   vector<pair<int, int>> edges;                // undirected (u, v), id = index
 *   LowLink ll(n, edges);
 *   ll.bridges;  ll.is_bridge[e];                // edge ids
 *   ll.articulation;  ll.is_articulation[v];     // vertices, increasing
 *   auto [k, comp] = ll.two_edge_components();   // comp[v] in [0, k): classes without bridges
 * Complexity: O(n + m).
 * Notes: Recursive DFS (depth up to n). Two parallel edges are never bridges.
 *   Vertex-biconnected components: graph/biconnected-components.h.
 */
#pragma once

struct LowLink {
    int n;
    vector<pair<int, int>> edges;
    vector<vector<pair<int, int>>> adj;  // (neighbour, edge id)
    vector<int> ord, low, bridges, articulation;
    vector<char> is_bridge, is_articulation;

    LowLink(int n_, const vector<pair<int, int>>& edges_)
        : n(n_), edges(edges_), adj(n_), ord(n_, -1), low(n_),
          is_bridge(edges_.size(), false), is_articulation(n_, false) {
        for (int i = 0; i < (int)edges.size(); i++) {
            auto [u, v] = edges[i];
            if (u == v) continue;  // self-loops never matter
            adj[u].push_back({v, i}), adj[v].push_back({u, i});
        }
        int timer = 0;
        auto dfs = [&](auto&& self, int u, int parent_edge) -> void {
            ord[u] = low[u] = timer++;
            int children = 0;
            for (auto [v, e] : adj[u]) {
                if (e == parent_edge) continue;  // skip the edge itself, not its parallel copies
                if (ord[v] == -1) {
                    children++;
                    self(self, v, e);
                    low[u] = min(low[u], low[v]);
                    if (low[v] > ord[u]) is_bridge[e] = true;
                    if (parent_edge != -1 && low[v] >= ord[u]) is_articulation[u] = true;
                } else {
                    low[u] = min(low[u], ord[v]);
                }
            }
            if (parent_edge == -1 && children >= 2) is_articulation[u] = true;
        };
        for (int v = 0; v < n; v++) {
            if (ord[v] == -1) dfs(dfs, v, -1);
        }
        for (int e = 0; e < (int)edges.size(); e++) {
            if (is_bridge[e]) bridges.push_back(e);
        }
        for (int v = 0; v < n; v++) {
            if (is_articulation[v]) articulation.push_back(v);
        }
    }

    pair<int, vector<int>> two_edge_components() const {
        vector<int> comp(n, -1);
        int k = 0;
        for (int s = 0; s < n; s++) {
            if (comp[s] != -1) continue;
            comp[s] = k;
            vector<int> stk = {s};
            while (!stk.empty()) {
                int u = stk.back();
                stk.pop_back();
                for (auto [v, e] : adj[u]) {
                    if (!is_bridge[e] && comp[v] == -1) comp[v] = k, stk.push_back(v);
                }
            }
            k++;
        }
        return {k, comp};
    }
};
