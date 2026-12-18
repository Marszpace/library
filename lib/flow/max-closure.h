/**
 * Title: Maximum Weight Closure (Project Selection)
 * Description: Choose a set of items maximizing total weight (weights may be negative)
 *   subject to "choosing u requires choosing v". Min cut: source -> v with capacity w[v]
 *   for gains, v -> sink with -w[v] for losses, u -> v with infinite capacity for each
 *   requirement; answer = sum of gains - min cut, chosen = source side.
 * Usage:
 *   vector<long long> w(n);
 *   vector<pair<int, int>> req;                   // (u, v): u chosen => v chosen
 *   auto [best, chosen] = max_weight_closure(w, req);   // chosen[v] true/false
 * Complexity: one Dinic run on n + 2 vertices and n + |req| edges.
 * Notes: Classic uses: projects needing tools; "take a box only with all boxes above it".
 *   For pairwise costs that are not plain implications, see flow/binary-optimization.h.
 */
#pragma once
#include "flow/dinic.h"

template <class T>
pair<T, vector<char>> max_weight_closure(const vector<T>& w, const vector<pair<int, int>>& req) {
    int n = (int)w.size(), src = n, snk = n + 1;
    Dinic<T> mf(n + 2);
    T gains = 0, inf = 1;
    for (T x : w) inf += x > 0 ? x : -x;
    for (int v = 0; v < n; v++) {
        if (w[v] > 0) mf.add_edge(src, v, w[v]), gains += w[v];
        else if (w[v] < 0) mf.add_edge(v, snk, -w[v]);
    }
    for (auto [u, v] : req) mf.add_edge(u, v, inf);
    T cut = mf.max_flow(src, snk);
    vector<char> side = mf.min_cut();
    side.resize(n);
    return {gains - cut, side};
}
