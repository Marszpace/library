/**
 * Title: Prüfer Code
 * Description: Bijection between labelled trees on n >= 2 vertices and sequences of length
 *   n - 2 over [0, n): repeatedly remove the smallest leaf and write down its neighbour.
 *   (So there are n^(n-2) labelled trees, and vertex v has degree 1 + #occurrences of v.)
 * Usage:
 *   vector<int> code = prufer_encode(n, edges);         // edges: vector<pair<int, int>>
 *   vector<pair<int, int>> edges = prufer_decode(code); // a tree on code.size() + 2 vertices
 * Complexity: O(n).
 */
#pragma once
#include <cassert>

inline vector<int> prufer_encode(int n, const vector<pair<int, int>>& edges) {
    assert(n >= 2 && (int)edges.size() == n - 1);
    vector<vector<int>> adj(n);
    for (auto [u, v] : edges) adj[u].push_back(v), adj[v].push_back(u);
    vector<int> parent(n, -1), order = {n - 1}, deg(n);  // rooted at n - 1, never removed
    for (int i = 0; i < (int)order.size(); i++)
        for (int c : adj[order[i]])
            if (c != parent[order[i]]) parent[c] = order[i], order.push_back(c);
    for (int v = 0; v < n; v++) deg[v] = (int)adj[v].size();
    vector<int> code(n - 2);
    int ptr = 0;
    while (deg[ptr] != 1) ptr++;
    int leaf = ptr;
    for (int i = 0; i < n - 2; i++) {
        int v = parent[leaf];
        code[i] = v;
        if (--deg[v] == 1 && v < ptr) {
            leaf = v;  // v just became the smallest leaf
        } else {
            do ptr++;
            while (deg[ptr] != 1);
            leaf = ptr;
        }
    }
    return code;
}

inline vector<pair<int, int>> prufer_decode(const vector<int>& code) {
    int n = (int)code.size() + 2;
    vector<int> deg(n, 1);
    for (int v : code) deg[v]++;
    vector<pair<int, int>> edges;
    int ptr = 0;
    while (deg[ptr] != 1) ptr++;
    int leaf = ptr;
    for (int v : code) {
        edges.push_back({leaf, v});
        if (--deg[v] == 1 && v < ptr) {
            leaf = v;
        } else {
            do ptr++;
            while (deg[ptr] != 1);
            leaf = ptr;
        }
    }
    edges.push_back({leaf, n - 1});
    return edges;
}
