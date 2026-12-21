/**
 * Title: Rotating Calipers (diameter, width)
 * Description: For a strictly convex polygon h (counterclockwise, as from convex_hull),
 *   walk the antipodal vertex j along with each edge i: j advances while it moves away
 *   from the line of edge i. hull_diameter gives the farthest pair of vertices (exact
 *   squared distance), hull_width the minimum distance between two parallel supporting
 *   lines. farthest_pair works on raw points and returns their indices.
 * Usage:
 *   auto [i, j] = hull_diameter(h);          // indices into h; h.size() == 1 gives {0, 0}
 *   long double w = hull_width(h);           // 0 for fewer than 3 vertices
 *   auto [p, q] = farthest_pair(pts);        // indices into pts, p != q (needs n >= 2)
 * Complexity: O(n) on a hull; farthest_pair O(n log n).
 * Notes: Exact for integer T; long long needs |coordinates| <= ~1e9.
 */
#pragma once
#include "geometry/convex-hull.h"
#include <cassert>

template <class T>
pair<int, int> hull_diameter(const vector<Point<T>>& h) {
    int n = (int)h.size();
    if (n <= 2) return {0, n - 1};
    pair<int, int> best{0, 1};
    T best_d = (h[1] - h[0]).norm2();
    for (int i = 0, j = 1; i < n; i++) {
        Point<T> edge = h[(i + 1) % n] - h[i];
        while (sgn(edge.cross(h[(j + 1) % n] - h[j])) > 0) j = (j + 1) % n;
        for (int k : {i, (i + 1) % n}) {
            T d = (h[j] - h[k]).norm2();
            if (d > best_d) best_d = d, best = {k, j};
        }
    }
    return best;
}

template <class T>
long double hull_width(const vector<Point<T>>& h) {
    int n = (int)h.size();
    if (n <= 2) return 0;
    long double best = numeric_limits<long double>::max();
    for (int i = 0, j = 1; i < n; i++) {
        Point<T> edge = h[(i + 1) % n] - h[i];
        while (sgn(edge.cross(h[(j + 1) % n] - h[j])) > 0) j = (j + 1) % n;
        best = min(best, (long double)edge.cross(h[j] - h[i]) / edge.abs());
    }
    return best;
}

template <class T>
pair<int, int> farthest_pair(const vector<Point<T>>& pts) {
    int n = (int)pts.size();
    assert(n >= 2);
    vector<Point<T>> h = convex_hull(pts);
    if (h.size() == 1) return {0, 1};  // all points equal
    auto [i, j] = hull_diameter(h);
    int a = -1, b = -1;
    for (int k = 0; k < n && (a < 0 || b < 0); k++) {
        if (a < 0 && pts[k] == h[i]) a = k;
        else if (b < 0 && pts[k] == h[j]) b = k;
    }
    return {a, b};
}
