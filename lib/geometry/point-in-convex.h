/**
 * Title: Convex Polygon Queries in O(log n)
 * Description: For a strictly convex polygon h in counterclockwise order with no three
 *   collinear vertices (the output of convex_hull):
 *   in_convex: point location by binary search over the fan from h[0].
 *   extreme_vertex: an index maximizing dot(dir, h[i]); the dot products along the cycle
 *     rise then fall, so a binary search on the edge directions finds the peak.
 *   line_convex_intersection: the chord of the line through a, b inside the polygon,
 *     from the extreme vertices on both sides of the line and a binary search on each
 *     monotone chain between them.
 * Usage:
 *   int s = in_convex(h, p);                 // 1 inside, 0 on the boundary, -1 outside
 *   int i = extreme_vertex(h, dir);          // max dot(dir, h[i])
 *   auto chord = line_convex_intersection(h, a, b);   // optional<pair<PointLD, PointLD>>
 * Complexity: O(log n) each.
 * Notes: Exact for integer T (|coordinates| <= ~1e9 for long long), except the chord end
 *   points, which are long double. A tangent line gives a degenerate chord (one vertex, or
 *   an edge when the line contains it).
 */
#pragma once
#include "geometry/lines-segments.h"

template <class T>
int in_convex(const vector<Point<T>>& h, const Point<T>& p) {
    int n = (int)h.size();
    if (n == 0) return -1;
    if (n == 1) return p == h[0] ? 0 : -1;
    if (n == 2) return on_segment(p, h[0], h[1]) ? 0 : -1;
    int o1 = orientation(h[0], h[1], p), o2 = orientation(h[0], h[n - 1], p);
    if (o1 < 0 || o2 > 0) return -1;  // outside the angle at h[0]
    int lo = 1, hi = n - 1;  // last lo with p left of (or on) the ray h[0] -> h[lo]
    while (hi - lo > 1) {
        int mid = (lo + hi) / 2;
        if (orientation(h[0], h[mid], p) >= 0) lo = mid;
        else hi = mid;
    }
    int o = orientation(h[lo], h[lo + 1], p);
    if (o < 0) return -1;
    if (o == 0) return 0;
    if ((lo == 1 && o1 == 0) || (lo + 1 == n - 1 && o2 == 0)) return 0;  // on h0-h1 or h0-h[n-1]
    return 1;
}

template <class T>
int extreme_vertex(const vector<Point<T>>& h, const Point<T>& dir) {
    int n = (int)h.size();
    if (n <= 2) return n == 2 && sgn(dir.dot(h[1] - h[0])) > 0 ? 1 : 0;
    auto up = [&](int i) { return sgn(dir.dot(h[(i + 1) % n] - h[i % n])); };  // edge i rises?
    auto is_peak = [&](int i) { return up(i) <= 0 && up(i + n - 1) > 0; };
    if (is_peak(0)) return 0;
    int lo = 0, hi = n;  // the peak lies in (lo, hi)
    while (lo + 1 < hi) {
        int m = (lo + hi) / 2;
        if (is_peak(m)) return m;
        int ls = up(lo), ms = up(m);
        // decide on which side of m the peak is, comparing the slopes at lo and m
        if (ls > ms || (ls == ms && ls == sgn(dir.dot(h[lo] - h[m])))) hi = m;
        else lo = m;
    }
    return lo;
}

template <class T>
optional<pair<PointLD, PointLD>> line_convex_intersection(const vector<Point<T>>& h, const Point<T>& a,
                                                          const Point<T>& b) {
    int n = (int)h.size();
    if (n == 0) return nullopt;
    Point<T> d = b - a;
    auto f = [&](int i) { return d.cross(h[i % n] - a); };  // > 0: left of the line
    auto cut = [&](int i, int j) {  // f(i) and f(j) on different sides (or f(j) == 0)
        long double fi = (long double)f(i), fj = (long double)f(j);
        return to_real(h[i % n]) + to_real(h[j % n] - h[i % n]) * (fi / (fi - fj));
    };
    if (n <= 2) {
        int s0 = sgn(f(0)), s1 = sgn(f(n - 1));
        if (s0 * s1 > 0) return nullopt;
        if (s0 == 0 && s1 == 0) return pair{to_real(h[0]), to_real(h[n - 1])};
        PointLD x = s0 == 0 ? to_real(h[0]) : s1 == 0 ? to_real(h[n - 1]) : cut(0, 1);
        return pair{x, x};
    }
    int imax = extreme_vertex(h, d.perp()), imin = extreme_vertex(h, -d.perp());
    int smax = sgn(f(imax)), smin = sgn(f(imin));
    if (smax < 0 || smin > 0) return nullopt;
    if (smax == 0 || smin == 0) {  // tangent: the vertex, or the edge on the line
        int z = smax == 0 ? imax : imin;
        PointLD p = to_real(h[z]);
        if (sgn(f(z + 1)) == 0) return pair{p, to_real(h[(z + 1) % n])};
        if (sgn(f(z + n - 1)) == 0) return pair{to_real(h[(z + n - 1) % n]), p};
        return pair{p, p};
    }
    // f rises along imin -> imax and falls along imax -> imin; find the sign change on each
    auto first_index = [&](int from, int len, auto pred) {  // smallest t in [1, len] with pred
        int lo = 1, hi = len;
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            if (pred(from + mid)) hi = mid;
            else lo = mid + 1;
        }
        return from + lo;
    };
    int j1 = first_index(imin, (imax - imin + n) % n, [&](int i) { return sgn(f(i)) >= 0; });
    int j2 = first_index(imax, (imin - imax + n) % n, [&](int i) { return sgn(f(i)) <= 0; });
    return pair{cut(j1 - 1, j1), cut(j2 - 1, j2)};
}
