/**
 * Title: 0-1 BFS
 * Description: Shortest paths when every edge weight is 0 or 1, using a deque instead of a
 *   heap: 0-edges push to the front, 1-edges to the back.
 * Usage:
 *   vector<vector<pair<int, int>>> g(n);         // g[u] = {(v, w)}, w in {0, 1}
 *   auto sp = bfs_01(g, s);                      // ShortestPaths<int>, as in graph/dijkstra.h
 *   sp.dist[v];  sp.path(t);
 * Complexity: O(n + m).
 */
#pragma once
#include "graph/dijkstra.h"
#include <cassert>

ShortestPaths<int> bfs_01(const vector<vector<pair<int, int>>>& g, int s) {
    int n = (int)g.size();
    ShortestPaths<int> sp{vector<int>(n, ShortestPaths<int>::INF), vector<int>(n, -1)};
    deque<int> dq;
    sp.dist[s] = 0;
    dq.push_back(s);
    vector<char> done(n, false);
    while (!dq.empty()) {
        int u = dq.front();
        dq.pop_front();
        if (done[u]) continue;  // a vertex may be queued twice; the first pop is final
        done[u] = true;
        for (auto [v, w] : g[u]) {
            assert(w == 0 || w == 1);
            if (sp.dist[u] + w < sp.dist[v]) {
                sp.dist[v] = sp.dist[u] + w, sp.par[v] = u;
                w == 0 ? dq.push_front(v) : dq.push_back(v);
            }
        }
    }
    return sp;
}
