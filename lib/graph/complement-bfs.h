/**
 * Title: BFS in the Complement Graph
 * Description: BFS distances and connected components of the complement of a sparse
 *   graph without building it. Unvisited vertices are kept in a list; scanning u keeps
 *   only the unvisited neighbours of u, so each scan costs O(deg u + #newly visited).
 * Usage:
 *   vector<vector<int>> adj(n);                     // undirected
 *   vector<int> d = complement_bfs(adj, s);         // -1 = unreachable in the complement
 *   vector<int> comp = complement_components(adj);  // ids 0, 1, ... by smallest vertex
 *   auto r = complement_search(adj, sources);       // r.dist, r.comp, r.count
 * Complexity: O(n + m).
 * Notes: complement_search starts a new BFS from each source not yet reached; dist is
 *   measured from the source of that BFS.
 */
#pragma once

struct ComplementSearch {
    vector<int> dist, comp;
    int count = 0;
};

inline ComplementSearch complement_search(const vector<vector<int>>& adj, const vector<int>& sources) {
    int n = (int)adj.size();
    ComplementSearch r{vector<int>(n, -1), vector<int>(n, -1), 0};
    vector<int> rest(n), mark(n, -1), q;
    iota(rest.begin(), rest.end(), 0);
    q.reserve(n);
    for (int s : sources) {
        if (r.comp[s] != -1) continue;
        r.comp[s] = r.count, r.dist[s] = 0;
        q.assign(1, s);
        for (size_t h = 0; h < q.size(); h++) {
            int u = q[h];
            for (int v : adj[u]) mark[v] = u;
            size_t kept = 0;
            for (size_t i = 0; i < rest.size(); i++) {
                int v = rest[i];
                if (r.comp[v] != -1) continue;  // visited: drop from the list
                if (mark[v] == u) {
                    rest[kept++] = v;
                } else {
                    r.comp[v] = r.count, r.dist[v] = r.dist[u] + 1;
                    q.push_back(v);
                }
            }
            rest.resize(kept);
        }
        r.count++;
    }
    return r;
}

inline vector<int> complement_bfs(const vector<vector<int>>& adj, int s) {
    return complement_search(adj, {s}).dist;
}

inline vector<int> complement_components(const vector<vector<int>>& adj) {
    vector<int> all(adj.size());
    iota(all.begin(), all.end(), 0);
    return complement_search(adj, all).comp;
}
