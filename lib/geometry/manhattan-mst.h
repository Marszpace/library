/**
 * Title: Manhattan MST
 * Description: Minimum spanning tree of points under |dx| + |dy|. For each point, only the
 *   nearest point in each of the 8 octants around it can be an MST neighbour; a sweep per
 *   octant pair finds them, giving at most 4n candidate edges for Kruskal.
 * Usage:
 *   vector<Point<long long>> ps;
 *   auto [cost, tree] = manhattan_mst(ps);           // tree: n - 1 pairs (i, j) of indices
 *   vector<tuple<int, int, long long>> c = manhattan_mst_candidates(ps);   // (i, j, w)
 * Complexity: O(n log n).
 * Notes: Coordinates up to ~1e18 / 4 in long long.
 */
#pragma once
#include "geometry/point.h"
#include "graph/mst.h"

inline vector<tuple<int, int, long long>> manhattan_mst_candidates(vector<Point<long long>> ps) {
    int n = (int)ps.size();
    vector<tuple<int, int, long long>> cand;
    vector<int> order(n);
    iota(order.begin(), order.end(), 0);
    for (int pass = 0; pass < 4; pass++) {
        // For every point j, find the nearest i in the octant {dx >= dy >= 0} of j (dx, dy
        // = p_i - p_j). Sweep by x + y; active points wait for their octant neighbour,
        // keyed by -y so that the ones below the current point come first.
        sort(order.begin(), order.end(),
             [&](int a, int b) { return ps[a].x + ps[a].y < ps[b].x + ps[b].y; });
        map<long long, int> waiting;
        for (int i : order) {
            for (auto it = waiting.lower_bound(-ps[i].y); it != waiting.end(); it = waiting.erase(it)) {
                int j = it->second;
                long long dx = ps[i].x - ps[j].x, dy = ps[i].y - ps[j].y;
                if (dy > dx) break;  // i is not in j's octant, nor in any later one's
                cand.push_back({i, j, dx + dy});
            }
            waiting[-ps[i].y] = i;
        }
        // rotate / reflect to cover the other octants (edges are undirected: 4 suffice)
        for (auto& p : ps) {
            if (pass % 2) p.x = -p.x;
            else swap(p.x, p.y);
        }
    }
    return cand;
}

inline pair<long long, vector<pair<int, int>>> manhattan_mst(const vector<Point<long long>>& ps) {
    auto cand = manhattan_mst_candidates(ps);
    auto [cost, ids] = kruskal((int)ps.size(), cand);
    vector<pair<int, int>> tree;
    for (int id : ids) tree.push_back({get<0>(cand[id]), get<1>(cand[id])});
    return {cost, tree};
}
