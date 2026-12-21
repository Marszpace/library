/**
 * Title: Minimum Enclosing Circle
 * Description: Welzl's algorithm, iterative: after a random shuffle, whenever a point lies
 *   outside the current circle it must be on the boundary of the answer for the prefix,
 *   so rebuild with it fixed (then with two points fixed, then three). The circle is
 *   kept as its 1-3 defining points, and "inside" is decided by exact predicates for
 *   integer T: the diameter test dot(a - q, b - q) <= 0 and the in-circle determinant.
 * Usage:
 *   auto mec = min_enclosing_circle(pts);    // pts nonempty
 *   mec.circle.c;  mec.circle.r;             // long double
 *   mec.locate(q);                           // 1 inside, 0 on the circle, -1 outside (exact)
 *   mec.defining;                            // the 1 to 3 points that fix the circle
 * Complexity: expected O(n).
 * Notes: Exact for integer T with |coordinates| <= ~1e8 (the in-circle determinant is
 *   computed in __int128). Floating T uses GEO_EPS.
 */
#pragma once
#include "geometry/circle.h"
#include <cassert>

template <class T>
struct EnclosingCircle {
    using W = conditional_t<is_floating_point_v<T>, long double, __int128>;
    vector<Point<T>> defining;
    Circle circle;

    explicit EnclosingCircle(vector<Point<T>> pts) : defining(std::move(pts)) {
        const auto& d = defining;
        if (d.size() == 1) circle = {to_real(d[0]), 0};
        else if (d.size() == 2) circle = {to_real(d[0] + d[1]) / 2, (to_real(d[0]) - to_real(d[1])).abs() / 2};
        else circle = *circumcircle(to_real(d[0]), to_real(d[1]), to_real(d[2]));
    }

    int locate(const Point<T>& q) const {
        const auto& d = defining;
        if (d.size() == 1) return q == d[0] ? 0 : -1;
        if (d.size() == 2) {
            Point<W> a(W(d[0].x - q.x), W(d[0].y - q.y)), b(W(d[1].x - q.x), W(d[1].y - q.y));
            return -sgn(a.dot(b));  // the angle a-q-b is obtuse inside, right on the circle
        }
        // in-circle determinant with rows (p - q, |p - q|^2); positive inside for CCW a, b, c
        Point<W> p[3];
        W len[3];
        for (int i = 0; i < 3; i++) {
            p[i] = Point<W>(W(d[i].x - q.x), W(d[i].y - q.y));
            len[i] = p[i].norm2();
        }
        W det = len[0] * p[1].cross(p[2]) + len[1] * p[2].cross(p[0]) + len[2] * p[0].cross(p[1]);
        return sgn(det) * orientation(d[0], d[1], d[2]);
    }
};

template <class T>
EnclosingCircle<T> min_enclosing_circle(vector<Point<T>> pts) {
    assert(!pts.empty());
    mt19937 rng((unsigned)chrono::steady_clock::now().time_since_epoch().count());
    shuffle(pts.begin(), pts.end(), rng);  // random order: expected O(n) rebuilds
    EnclosingCircle<T> mec({pts[0]});
    for (int i = 1; i < (int)pts.size(); i++) {
        if (mec.locate(pts[i]) >= 0) continue;
        mec = EnclosingCircle<T>({pts[i]});
        for (int j = 0; j < i; j++) {
            if (mec.locate(pts[j]) >= 0) continue;
            mec = EnclosingCircle<T>({pts[i], pts[j]});
            for (int k = 0; k < j; k++) {
                if (mec.locate(pts[k]) >= 0) continue;
                assert(orientation(pts[i], pts[j], pts[k]) != 0);
                mec = EnclosingCircle<T>({pts[i], pts[j], pts[k]});
            }
        }
    }
    return mec;
}
