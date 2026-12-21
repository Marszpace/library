/**
 * Title: Closest Pair of Points
 * Description: Sweep by x keeping the points within the current best distance of the sweep
 *   line in a set ordered by y; each new point only needs the set entries whose y is within
 *   the best distance. Distances are compared exactly as squared values (integer T).
 * Usage:
 *   auto [i, j] = closest_pair(pts);         // indices, i != j; needs pts.size() >= 2
 * Complexity: O(n log n).
 * Notes: long long needs |coordinates| <= ~1e9 (squared distances up to 8e18).
 */
#pragma once
#include "geometry/point.h"
#include <cassert>

template <class T>
pair<int, int> closest_pair(const vector<Point<T>>& pts) {
    int n = (int)pts.size();
    assert(n >= 2);
    vector<int> ord(n);
    iota(ord.begin(), ord.end(), 0);
    sort(ord.begin(), ord.end(), [&](int a, int b) { return pts[a] < pts[b]; });
    pair<int, int> best{ord[0], ord[1]};
    T best_d2 = (pts[ord[0]] - pts[ord[1]]).norm2();
    set<pair<T, int>> active;  // (y, index) of points with x within reach of the sweep
    for (int i = 0, left = 0; i < n; i++) {
        const Point<T>& p = pts[ord[i]];
        while (left < i) {
            T dx = p.x - pts[ord[left]].x;
            if (!(dx > 0 && dx * dx > best_d2)) break;
            active.erase({pts[ord[left]].y, ord[left]});
            left++;
        }
        // reach >= sqrt(best_d2); candidates are checked exactly anyway
        long double root = sqrtl((long double)best_d2);
        T reach = is_integral_v<T> ? T(ceill(root)) + 1 : T(root);
        for (auto it = active.lower_bound({p.y - reach, INT_MIN}); it != active.end() && it->first <= p.y + reach; ++it) {
            T d2 = (pts[it->second] - p).norm2();
            if (d2 < best_d2) best_d2 = d2, best = {it->second, ord[i]};
        }
        if (best_d2 == 0) break;  // also keeps many duplicate points from piling up
        active.insert({p.y, ord[i]});
    }
    return best;
}
