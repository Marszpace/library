/**
 * Title: Biconnected Components and Block-Cut Tree
 * Description: Splits the edges of an undirected graph into maximal 2-vertex-connected
 *   blocks (a bridge is a block of 2 vertices; an isolated vertex is a block of 1).
 *   Articulation points are exactly the vertices in more than one block.
 * Usage:
 *   vector<pair<int, int>> edges;                // undirected (u, v), id = index
 *   BiconnectedComponents bc(n, edges);
 *   bc.comps[i];  bc.comp_edges[i];              // vertices / edge ids of block i
 *   bc.edge_comp[e];                             // block of edge e (-1 for self-loops)
 *   bc.is_articulation[v];
 *   auto tree = bc.block_cut_tree();             // nodes: vertices 0..n-1, block i = n + i
 * Complexity: O(n + m).
 * Notes: Recursive DFS (depth up to n). Parallel edges land in the same block.
 */
#pragma once

struct BiconnectedComponents {
    int n;
    vector<vector<int>> comps, comp_edges;
    vector<int> edge_comp;
    vector<char> is_articulation;

    BiconnectedComponents(int n_, const vector<pair<int, int>>& edges)
        : n(n_), edge_comp(edges.size(), -1), is_articulation(n_, false) {
        vector<vector<pair<int, int>>> adj(n);
        for (int i = 0; i < (int)edges.size(); i++) {
            auto [u, v] = edges[i];
            if (u != v) adj[u].push_back({v, i}), adj[v].push_back({u, i});
        }
        vector<int> ord(n, -1), low(n), estk, seen(n, -1);
        int timer = 0;
        auto dfs = [&](auto&& self, int u, int parent_edge) -> void {
            ord[u] = low[u] = timer++;
            int children = 0;
            for (auto [v, e] : adj[u]) {
                if (e == parent_edge) continue;
                if (ord[v] == -1) {
                    children++;
                    estk.push_back(e);
                    self(self, v, e);
                    low[u] = min(low[u], low[v]);
                    if (low[v] >= ord[u]) {  // u separates v's subtree: pop one block
                        if (parent_edge != -1 || children >= 2) is_articulation[u] = true;
                        int id = (int)comps.size();
                        comps.emplace_back(), comp_edges.emplace_back();
                        while (true) {
                            int f = estk.back();
                            estk.pop_back();
                            edge_comp[f] = id, comp_edges[id].push_back(f);
                            for (int x : {edges[f].first, edges[f].second}) {
                                if (seen[x] != id) seen[x] = id, comps[id].push_back(x);
                            }
                            if (f == e) break;
                        }
                    }
                } else if (ord[v] < ord[u]) {  // back edge to an ancestor (seen once)
                    estk.push_back(e);
                    low[u] = min(low[u], ord[v]);
                }
            }
            if (parent_edge == -1 && children >= 2) is_articulation[u] = true;
        };
        for (int v = 0; v < n; v++) {
            if (ord[v] != -1) continue;
            dfs(dfs, v, -1);
            if (adj[v].empty()) comps.push_back({v}), comp_edges.emplace_back();
        }
    }

    vector<vector<int>> block_cut_tree() const {
        vector<vector<int>> t(n + comps.size());
        for (int i = 0; i < (int)comps.size(); i++) {
            for (int v : comps[i]) t[v].push_back(n + i), t[n + i].push_back(v);
        }
        return t;
    }
};
