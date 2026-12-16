/**
 * Title: Incremental SCC (Offline)
 * Description: Directed edges are added in order 0..m-1. For each edge i, returns the
 *   first time t (an edge index, t >= i) at which its endpoints become strongly connected,
 *   or -1 if never. Uniting the endpoints of all edges with time <= t in a DSU gives the
 *   SCC partition after edge t. Divide and conquer on time: edges whose time is known to
 *   lie in [l, r) are split by one SCC run on the edges before mid, with all merges before
 *   l already contracted.
 * Usage:
 *   vector<pair<int, int>> edges;                  // a -> b, in insertion order
 *   vector<int> t = incremental_scc(n, edges);
 *   // sweep: sort edge ids by t (skip -1), unite endpoints while t <= current time
 * Complexity: O(m log m alpha(n)) time, O(n + m) memory. Iterative (no deep recursion).
 */
#pragma once
#include "ds/dsu.h"

inline vector<int> incremental_scc(int n, const vector<pair<int, int>>& edges) {
    int m = (int)edges.size();
    vector<int> time(m, -1), ids(m), tmp(m), local(n, -1), verts;
    iota(ids.begin(), ids.end(), 0);
    DSU dsu(n);
    // scratch for one SCC run on the contracted graph (local vertex ids < n)
    vector<int> head(n + 1), adj(m), ord(n), low(n), comp(n), pos(n), stk, call;
    vector<pair<int, int>> ends(m);

    // contracted graph with k vertices and the arcs ends[lo, cut): comp[] = SCC ids
    auto tarjan = [&](int k, int lo, int cut) {
        fill(head.begin(), head.begin() + k + 1, 0);
        for (int i = lo; i < cut; i++) head[ends[i].first + 1]++;
        for (int v = 0; v < k; v++) head[v + 1] += head[v];
        for (int v = 0; v < k; v++) pos[v] = head[v], ord[v] = comp[v] = -1;
        for (int i = lo; i < cut; i++) adj[pos[ends[i].first]++] = ends[i].second;
        int timer = 0, count = 0;
        for (int s = 0; s < k; s++) {
            if (ord[s] != -1) continue;
            auto enter = [&](int v) {
                ord[v] = low[v] = timer++, pos[v] = head[v];
                stk.push_back(v), call.push_back(v);
            };
            enter(s);
            while (!call.empty()) {
                int v = call.back();
                if (pos[v] < head[v + 1]) {
                    int w = adj[pos[v]++];
                    if (ord[w] == -1) enter(w);
                    else if (comp[w] == -1) low[v] = min(low[v], ord[w]);  // w is on the stack
                    continue;
                }
                call.pop_back();
                if (!call.empty()) low[call.back()] = min(low[call.back()], low[v]);
                if (low[v] == ord[v]) {
                    int w;
                    do w = stk.back(), stk.pop_back(), comp[w] = count;
                    while (w != v);
                    count++;
                }
            }
        }
    };

    // ids[lo, hi): edges with time in [l, r), sorted by index; time m means "never".
    // All merges before time l are already in dsu.
    auto solve = [&](auto&& self, int l, int r, int lo, int hi) -> void {
        if (lo == hi) return;
        if (r - l == 1) {
            if (l < m)
                for (int i = lo; i < hi; i++)
                    time[ids[i]] = l, dsu.unite(edges[ids[i]].first, edges[ids[i]].second);
            return;
        }
        int mid = (l + r) / 2, cut = lo;
        while (cut < hi && ids[cut] < mid) cut++;  // edges present before time mid
        verts.clear();
        auto get = [&](int v) {
            v = dsu.find(v);
            if (local[v] == -1) local[v] = (int)verts.size(), verts.push_back(v);
            return local[v];
        };
        for (int i = lo; i < cut; i++) {
            int a = get(edges[ids[i]].first);
            ends[i] = {a, get(edges[ids[i]].second)};
        }
        tarjan((int)verts.size(), lo, cut);
        for (int v : verts) local[v] = -1;
        // stable partition: edges already inside an SCC before mid go left
        int split = lo, rest = 0;
        for (int i = lo; i < hi; i++) {
            if (i < cut && comp[ends[i].first] == comp[ends[i].second]) ids[split++] = ids[i];
            else tmp[rest++] = ids[i];
        }
        copy(tmp.begin(), tmp.begin() + rest, ids.begin() + split);
        self(self, l, mid, lo, split);
        self(self, mid, r, split, hi);
    };
    solve(solve, 0, m + 1, 0, m);
    return time;
}
