/**
 * Title: Convex Hull (Monotone Chain)
 * Description: Vertices of the convex hull in counterclockwise order, starting from the
 *   smallest point (by x, then y). Points on hull edges and duplicates are dropped.
 * Usage:
 *   vector<Point<long long>> hull = convex_hull(pts);
 *   // all points equal: 1 vertex; all collinear: the 2 extremes; empty input: empty
 * Complexity: O(n log n).
 * Notes: To keep collinear boundary points, change "<= 0" to "< 0" below (then all-collinear
 *   input needs special handling).
 */
#pragma once
#include "geometry/point.h"

template <class T>
vector<Point<T>> convex_hull(vector<Point<T>> pts) {
    sort(pts.begin(), pts.end());
    pts.erase(unique(pts.begin(), pts.end()), pts.end());
    int n = (int)pts.size();
    if (n <= 2) return pts;
    vector<Point<T>> hull(2 * n);
    int k = 0;
    // Lower hull left to right, then upper hull right to left; pop while not turning left.
    for (int pass = 0; pass < 2; pass++) {
        int start = k;
        for (int i = 0; i < n; i++) {
            const Point<T>& p = pass == 0 ? pts[i] : pts[n - 1 - i];
            while (k >= start + 2 && orientation(hull[k - 2], hull[k - 1], p) <= 0) k--;
            hull[k++] = p;
        }
        k--;  // the last point starts the other chain
    }
    hull.resize(k);
    return hull;
}
