/**
 * Title: Lines and Segments
 * Description: Predicates are exact for integer T (orientation and dot signs); constructions
 *   (intersection points, distances, projections) return long double. A line is given by
 *   two distinct points a, b; a segment [a, b] is closed and may be a single point.
 * Usage:
 *   using P = Point<long long>;
 *   on_segment(p, a, b);                     // p on segment [a, b]
 *   segments_intersect(a, b, c, d);          // closed segments share a point
 *   vector<PointLD> s = segment_intersection(a, b, c, d);   // {} / {p} / {p, q} (overlap)
 *   optional<PointLD> x = line_intersection(a, b, c, d);    // nullopt if parallel or equal
 *   dist_point_line(p, a, b);  dist_point_segment(p, a, b);  dist_segments(a, b, c, d);
 *   PointLD h = projection(p, a, b);  PointLD r = reflection(p, a, b);
 *   PointLD q = similarity_map(p0, p1, q0, q1, r);   // the map p0->q0, p1->q1 applied to r
 *   to_real(p);                              // Point<T> -> Point<long double>
 * Complexity: O(1) each.
 * Notes: Side of p relative to a -> b is orientation(a, b, p) (point.h). For long long the
 *   exact predicates need |coordinates| <= ~1e9.
 */
#pragma once
#include "geometry/point.h"

using PointLD = Point<long double>;

template <class T>
PointLD to_real(const Point<T>& p) {
    return PointLD((long double)p.x, (long double)p.y);
}

template <class T>
bool on_segment(const Point<T>& p, const Point<T>& a, const Point<T>& b) {
    return orientation(a, b, p) == 0 && sgn((a - p).dot(b - p)) <= 0;
}

template <class T>
bool segments_intersect(const Point<T>& a, const Point<T>& b, const Point<T>& c, const Point<T>& d) {
    int o1 = orientation(a, b, c), o2 = orientation(a, b, d);
    int o3 = orientation(c, d, a), o4 = orientation(c, d, b);
    if (o1 * o2 < 0 && o3 * o4 < 0) return true;  // proper crossing
    return on_segment(c, a, b) || on_segment(d, a, b) || on_segment(a, c, d) || on_segment(b, c, d);
}

template <class T>
optional<PointLD> line_intersection(const Point<T>& a, const Point<T>& b, const Point<T>& c, const Point<T>& d) {
    T den = (b - a).cross(d - c);
    if (sgn(den) == 0) return nullopt;
    long double t = (long double)(c - a).cross(d - c) / (long double)den;
    return to_real(a) + to_real(b - a) * t;
}

template <class T>
vector<PointLD> segment_intersection(const Point<T>& a, const Point<T>& b, const Point<T>& c, const Point<T>& d) {
    if (!segments_intersect(a, b, c, d)) return {};
    if (sgn((b - a).cross(d - c)) != 0) return {*line_intersection(a, b, c, d)};
    // parallel and touching: collinear overlap; its ends are among the four endpoints
    vector<Point<T>> cand;
    for (const auto& p : {a, b})
        if (on_segment(p, c, d)) cand.push_back(p);
    for (const auto& p : {c, d})
        if (on_segment(p, a, b)) cand.push_back(p);
    sort(cand.begin(), cand.end());
    cand.erase(unique(cand.begin(), cand.end()), cand.end());
    vector<PointLD> res;
    res.push_back(to_real(cand.front()));
    if (cand.size() > 1) res.push_back(to_real(cand.back()));
    return res;
}

template <class T>
long double dist_point_line(const Point<T>& p, const Point<T>& a, const Point<T>& b) {
    return fabsl((long double)(b - a).cross(p - a)) / (b - a).abs();
}

template <class T>
long double dist_point_segment(const Point<T>& p, const Point<T>& a, const Point<T>& b) {
    if (a == b || sgn((p - a).dot(b - a)) <= 0) return (p - a).abs();
    if (sgn((p - b).dot(a - b)) <= 0) return (p - b).abs();
    return dist_point_line(p, a, b);
}

template <class T>
long double dist_segments(const Point<T>& a, const Point<T>& b, const Point<T>& c, const Point<T>& d) {
    if (segments_intersect(a, b, c, d)) return 0;
    return min({dist_point_segment(a, c, d), dist_point_segment(b, c, d), dist_point_segment(c, a, b),
                dist_point_segment(d, a, b)});
}

template <class T>
PointLD projection(const Point<T>& p, const Point<T>& a, const Point<T>& b) {
    PointLD ra = to_real(a), v = to_real(b - a);
    return ra + v * ((long double)(p - a).dot(b - a) / v.norm2());
}

template <class T>
PointLD reflection(const Point<T>& p, const Point<T>& a, const Point<T>& b) {
    return projection(p, a, b) * 2 - to_real(p);
}

// The rotation + scaling + translation taking p0 to q0 and p1 to q1 (p0 != p1), applied to r.
template <class T>
PointLD similarity_map(const Point<T>& p0, const Point<T>& p1, const Point<T>& q0, const Point<T>& q1,
                       const Point<T>& r) {
    PointLD dp = to_real(p1 - p0), dq = to_real(q1 - q0), v = to_real(r - p0);
    // complex arithmetic: q0 + v * dq / dp
    long double den = dp.norm2();
    PointLD ratio((dq.x * dp.x + dq.y * dp.y) / den, (dq.y * dp.x - dq.x * dp.y) / den);
    return to_real(q0) + PointLD(v.x * ratio.x - v.y * ratio.y, v.x * ratio.y + v.y * ratio.x);
}
