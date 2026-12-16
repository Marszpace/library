/**
 * Title: Euler Path / Circuit (Hierholzer)
 * Description: A trail using every edge exactly once, as vertices v_0..v_m and edge ids
 *   e_0..e_{m-1} (edge e_i joins v_i and v_{i+1}), or nullopt if none exists. Directed or
 *   undirected; multi-edges and self-loops are fine. With start >= 0 the trail must begin
 *   there; a circuit exists iff the result starts and ends at the same vertex.
 * Usage:
 *   auto t = euler_path(n, edges, true);  // edges: vector<pair<int, int>>; true = directed
 *   if (t) t->vertices, t->edges;
 *   euler_path(n, edges, false, 0);       // undirected, must start at 0
 * Complexity: O(n + m).
 * Notes: with no edges the trail is the single vertex start (0 if start = -1).
 */
#pragma once

struct EulerTrail {
    vector<int> vertices, edges;
};

inline optional<EulerTrail> euler_path(int n, const vector<pair<int, int>>& edges, bool directed,
                                       int start = -1) {
    int m = (int)edges.size();
    vector<vector<pair<int, int>>> adj(n);  // (to, edge id)
    vector<int> balance(n, 0), deg(n, 0);   // directed: out - in; undirected: degree parity
    for (int i = 0; i < m; i++) {
        auto [u, v] = edges[i];
        adj[u].push_back({v, i});
        deg[u]++, deg[v]++;
        if (directed) balance[u]++, balance[v]--;
        else adj[v].push_back({u, i}), balance[u] ^= 1, balance[v] ^= 1;
    }
    if (m == 0) return EulerTrail{{start == -1 ? 0 : start}, {}};
    // Where may the trail start? Directed: the vertex with out - in = 1 (else any with edges);
    // undirected: an odd vertex (else any with edges).
    vector<int> odd;
    for (int v = 0; v < n; v++) {
        if (directed && balance[v] != 0) {
            if (balance[v] > 1 || balance[v] < -1) return nullopt;
            if (balance[v] == 1) odd.push_back(v);
        } else if (!directed && balance[v]) {
            odd.push_back(v);
        }
    }
    int unbalanced = 0;
    for (int v = 0; v < n; v++) unbalanced += balance[v] != 0;
    if (unbalanced > 2 || (!directed && unbalanced == 1)) return nullopt;
    if (unbalanced == 0) {
        if (start == -1)
            for (int v = 0; v < n && start == -1; v++)
                if (deg[v]) start = v;
        if (deg[start] == 0) return nullopt;
    } else if (start == -1) {
        start = odd[0];
    } else if (find(odd.begin(), odd.end(), start) == odd.end()) {
        return nullopt;
    }
    // Hierholzer: walk unused edges; when stuck, the vertex is final in the trail.
    vector<int> ptr(n, 0);
    vector<char> used(m, false);
    vector<pair<int, int>> stk = {{start, -1}};  // (vertex, edge used to reach it)
    EulerTrail res;
    while (!stk.empty()) {
        int v = stk.back().first;
        while (ptr[v] < (int)adj[v].size() && used[adj[v][ptr[v]].second]) ptr[v]++;
        if (ptr[v] == (int)adj[v].size()) {
            res.vertices.push_back(v);
            if (stk.back().second != -1) res.edges.push_back(stk.back().second);
            stk.pop_back();
        } else {
            auto [to, id] = adj[v][ptr[v]++];
            used[id] = true;
            stk.push_back({to, id});
        }
    }
    if ((int)res.edges.size() != m) return nullopt;  // edges in another component
    reverse(res.vertices.begin(), res.vertices.end());
    reverse(res.edges.begin(), res.edges.end());
    return res;
}
