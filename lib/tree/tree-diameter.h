/**
 * Title: Tree Diameter
 * Description: Longest path in a tree with non-negative edge weights: the farthest vertex
 *   from any vertex is an endpoint of a diameter; the farthest from it is the other end.
 * Usage:
 *   vector<vector<pair<int, long long>>> g(n);   // g[u] = {(v, w)}, undirected, w >= 0
 *   auto [len, path] = tree_diameter(g);         // path: vertices from one end to the other
 * Complexity: O(n).
 */
#pragma once
#include <cassert>

template <class T>
pair<T, vector<int>> tree_diameter(const vector<vector<pair<int, T>>>& g) {
    int n = (int)g.size();
    vector<T> dist(n);
    vector<int> par(n);
    auto farthest = [&](int s) {  // fills dist / par from s, returns the farthest vertex
        dist[s] = T(0), par[s] = -1;
        vector<int> stk = {s};
        int best = s;
        while (!stk.empty()) {
            int u = stk.back();
            stk.pop_back();
            if (dist[u] > dist[best]) best = u;
            for (auto& [v, w] : g[u]) {
                assert(w >= T(0));
                if (v != par[u]) par[v] = u, dist[v] = dist[u] + w, stk.push_back(v);
            }
        }
        return best;
    };
    int a = farthest(0), b = farthest(a);
    vector<int> path;
    for (int v = b; v != -1; v = par[v]) path.push_back(v);
    return {dist[b], path};
}
