/**
 * Title: Triangle and 4-Cycle Counting
 * Description: In a simple undirected graph, enumerate every triangle once, and count
 *   4-cycles. Vertices are ranked by (degree, id) and edges oriented towards the higher
 *   rank, so every vertex has O(sqrt m) higher-ranked neighbours.
 * Usage:
 *   vector<pair<int, int>> edges;                         // simple: no loops, no multi-edges
 *   enumerate_triangles(n, edges, [&](int a, int b, int c) { ... });   // each once
 *   long long t = count_triangles(n, edges);
 *   long long q = count_four_cycles(n, edges);           // unordered 4-cycles
 * Complexity: O(n + m sqrt m) each.
 */
#pragma once

inline vector<vector<int>> degree_oriented_graph(int n, const vector<pair<int, int>>& edges) {
    vector<int> deg(n, 0);
    for (auto [u, v] : edges) deg[u]++, deg[v]++;
    vector<vector<int>> out(n);
    for (auto [u, v] : edges) {
        bool up = deg[u] < deg[v] || (deg[u] == deg[v] && u < v);
        if (up) out[u].push_back(v);
        else out[v].push_back(u);
    }
    return out;
}

template <class F>
void enumerate_triangles(int n, const vector<pair<int, int>>& edges, F f) {
    auto out = degree_oriented_graph(n, edges);
    vector<int> mark(n, -1);
    for (int u = 0; u < n; u++) {
        for (int v : out[u]) mark[v] = u;
        for (int v : out[u])
            for (int w : out[v])
                if (mark[w] == u) f(u, v, w);
    }
}

inline long long count_triangles(int n, const vector<pair<int, int>>& edges) {
    long long cnt = 0;
    enumerate_triangles(n, edges, [&](int, int, int) { cnt++; });
    return cnt;
}

inline long long count_four_cycles(int n, const vector<pair<int, int>>& edges) {
    vector<int> deg(n, 0);
    vector<vector<int>> adj(n);
    for (auto [u, v] : edges) deg[u]++, deg[v]++, adj[u].push_back(v), adj[v].push_back(u);
    auto below = [&](int a, int b) { return deg[a] < deg[b] || (deg[a] == deg[b] && a < b); };
    // each 4-cycle u-v-w-v' is counted at its top-ranked vertex u, as a pair of paths u-v-w
    vector<long long> paths(n, 0);
    long long total = 0;
    for (int u = 0; u < n; u++) {
        for (int v : adj[u])
            if (below(v, u))
                for (int w : adj[v])
                    if (below(w, u)) total += paths[w]++;
        for (int v : adj[u])
            if (below(v, u))
                for (int w : adj[v]) paths[w] = 0;
    }
    return total;
}
