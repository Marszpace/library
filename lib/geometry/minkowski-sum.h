/**
 * Title: Minkowski Sum of Convex Polygons
 * Description: {p + q : p in P, q in Q} for convex P and Q in counterclockwise order
 *   (as from convex_hull; 1 or 2 vertices are fine). Start both at their lowest vertex
 *   (min y, then min x), whose sum is the lowest vertex of the result. Then merge the two
 *   edge sequences, which are already sorted by angle, taking parallel edges together.
 * Usage:
 *   vector<Point<long long>> s = minkowski_sum(p, q);    // CCW, starts at the lowest vertex
 *   // distance between disjoint convex P and Q: distance from the origin to P + (-Q)
 * Complexity: O(|P| + |Q|).
 * Notes: Strictly convex inputs give a strictly convex output (no collinear vertices).
 */
#pragma once
#include "geometry/point.h"

template <class T>
vector<Point<T>> minkowski_sum(vector<Point<T>> p, vector<Point<T>> q) {
    if (p.empty() || q.empty()) return {};
    auto start_low = [](vector<Point<T>>& v) {
        auto low = min_element(v.begin(), v.end(), [](const Point<T>& a, const Point<T>& b) {
            return sgn(a.y - b.y) != 0 ? a.y < b.y : a.x < b.x;
        });
        rotate(v.begin(), low, v.end());
    };
    start_low(p), start_low(q);
    int n = (int)p.size(), m = (int)q.size();
    if (n == 1 || m == 1) {  // translate the other polygon
        if (n == 1) swap(p, q), swap(n, m);
        for (auto& v : p) v = v + q[0];
        return p;
    }
    // Each polygon turns by at most pi per vertex, so the two current edges are less than
    // pi apart in angle and the sign of their cross product says which comes first.
    vector<Point<T>> res;
    int i = 0, j = 0;
    while (i < n || j < m) {
        res.push_back(p[i % n] + q[j % m]);
        Point<T> ep = p[(i + 1) % n] - p[i % n], eq = q[(j + 1) % m] - q[j % m];
        int s;  // > 0: take ep first, < 0: eq first, 0: parallel, take both
        if (i == n) s = -1;
        else if (j == m) s = 1;
        else s = sgn(ep.cross(eq));
        if (s >= 0) i++;
        if (s <= 0) j++;
    }
    return res;
}
