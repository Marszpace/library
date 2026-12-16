// Brute-force reference for graphs with negative weights (small n): returns the distance
// matrix with INF (unreachable) and NEG_INF (unbounded below).
#pragma once
#include "test-utils.h"

namespace brute {
using ll = long long;
const ll INF = LLONG_MAX, NEG_INF = LLONG_MIN;

inline vector<vector<ll>> all_pairs(int n, const vector<tuple<int, int, ll>>& edges) {
    vector<vector<char>> reach(n, vector<char>(n, false));
    for (int i = 0; i < n; i++) reach[i][i] = true;
    for (auto& [u, v, w] : edges) reach[u][v] = true;
    for (int k = 0; k < n; k++)
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++) reach[i][j] |= reach[i][k] && reach[k][j];
    // c lies on a negative cycle iff the shortest closed walk through c is negative; with
    // small weights, walks of length <= n^2 suffice (cycles decompose into simple ones).
    vector<char> on_neg(n, false);
    for (int c = 0; c < n; c++) {
        vector<ll> d(n, INF);
        d[c] = 0;
        for (int r = 0; r < n; r++) {
            vector<ll> nd = d;
            for (auto& [u, v, w] : edges)
                if (d[u] != INF) nd[v] = min(nd[v], d[u] + w);
            d = nd;
        }
        // a negative cycle through c exists iff some simple cycle c -> ... -> c is negative,
        // or c is on a negative cycle; check: after n rounds, any edge into c still improves.
        for (auto& [u, v, w] : edges)
            if (v == c && d[u] != INF && d[u] + w < 0) on_neg[c] = true;
    }
    vector<vector<ll>> res(n, vector<ll>(n, INF));
    for (int s = 0; s < n; s++) {
        // shortest simple paths by DFS over all simple paths
        vector<ll> best(n, INF);
        vector<char> used(n, false);
        auto dfs = [&](auto&& self, int u, ll len) -> void {
            best[u] = min(best[u], len);
            used[u] = true;
            for (auto& [a, b, w] : edges)
                if (a == u && !used[b]) self(self, b, len + w);
            used[u] = false;
        };
        dfs(dfs, s, 0);
        for (int t = 0; t < n; t++) {
            res[s][t] = best[t];
            for (int c = 0; c < n; c++)
                if (on_neg[c] && reach[s][c] && reach[c][t]) res[s][t] = NEG_INF;
        }
    }
    return res;
}
}  // namespace brute
