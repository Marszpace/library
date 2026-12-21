/**
 * Title: Circles
 * Description: Circle constructions in long double (tolerance GEO_EPS through sgn).
 *   Intersection results are listed with tangency giving a single point.
 *   tangents_from_point gives the touching points of the tangents through p.
 *   common_tangents gives each common tangent line as its two touching points.
 *   It lists the outer ones first, then the inner ones, so 4 / 3 / 2 / 1 / 0 lines for
 *   separate / externally tangent / crossing / internally tangent / nested circles.
 * Usage:
 *   Circle c{PointLD(0, 0), 5};
 *   vector<PointLD> v = circle_line_intersection(c, a, b);   // line through a != b
 *   vector<PointLD> w = circle_circle_intersection(c1, c2);  // {} for equal centers
 *   vector<PointLD> t = tangents_from_point(c, p);           // {} if p inside, {p} if on c
 *   vector<pair<PointLD, PointLD>> ct = common_tangents(c1, c2);  // (on c1, on c2)
 *   optional<Circle> cc = circumcircle(a, b, c);              // nullopt if collinear
 *   long double s = circle_intersection_area(c1, c2);
 * Complexity: O(1) each.
 * Notes: Inputs are PointLD; convert integer points with to_real.
 */
#pragma once
#include "geometry/lines-segments.h"

struct Circle {
    PointLD c;
    long double r;
};

inline vector<PointLD> circle_line_intersection(const Circle& c, const PointLD& a, const PointLD& b) {
    PointLD h = projection(c.c, a, b), dir = b - a;
    long double s = c.r * c.r - (c.c - h).norm2();  // (half chord)^2
    if (sgn(s) < 0) return {};
    if (sgn(s) == 0) return {h};
    PointLD off = dir * (sqrtl(s) / dir.abs());
    return {h - off, h + off};
}

inline vector<PointLD> circle_circle_intersection(const Circle& c1, const Circle& c2) {
    PointLD d = c2.c - c1.c;
    long double dist = d.abs();
    if (sgn(dist) == 0 || sgn(dist - (c1.r + c2.r)) > 0 || sgn(dist - fabsl(c1.r - c2.r)) < 0) return {};
    long double along = (dist * dist + c1.r * c1.r - c2.r * c2.r) / (2 * dist);  // from c1 to the chord
    long double h2 = c1.r * c1.r - along * along;
    PointLD mid = c1.c + d * (along / dist);
    if (sgn(h2) <= 0) return {mid};
    PointLD off = d.perp() * (sqrtl(h2) / dist);
    return {mid - off, mid + off};
}

inline vector<PointLD> tangents_from_point(const Circle& c, const PointLD& p) {
    PointLD v = p - c.c;
    long double d2 = v.norm2(), s = d2 - c.r * c.r;
    if (sgn(s) < 0) return {};
    if (sgn(s) == 0) return {p};
    PointLD base = c.c + v * (c.r * c.r / d2), off = v.perp() * (c.r * sqrtl(s) / d2);
    return {base - off, base + off};
}

inline vector<pair<PointLD, PointLD>> common_tangents(const Circle& c1, const Circle& c2) {
    vector<pair<PointLD, PointLD>> res;
    PointLD d = c2.c - c1.c;
    long double d2 = d.norm2();
    if (sgn(d2) == 0) return res;
    // unit normal n of a tangent satisfies dot(n, d) = r1 - r2' with r2' = r2 (outer) or -r2 (inner)
    for (long double r2 : {c2.r, -c2.r}) {
        long double dr = c1.r - r2, h2 = d2 - dr * dr;
        if (sgn(h2) < 0) continue;
        long double h = sqrtl(max(h2, 0.0L));
        for (int side : {1, -1}) {
            PointLD n = (d * dr + d.perp() * (h * side)) / d2;
            res.push_back({c1.c + n * c1.r, c2.c + n * r2});
            if (sgn(h2) == 0) break;  // the two coincide
        }
    }
    return res;
}

inline optional<Circle> circumcircle(const PointLD& a, const PointLD& b, const PointLD& c) {
    PointLD u = b - a, v = c - a;
    long double den = 2 * u.cross(v);
    if (sgn(den) == 0) return nullopt;
    PointLD center = a + PointLD(v.y * u.norm2() - u.y * v.norm2(), u.x * v.norm2() - v.x * u.norm2()) / den;
    return Circle{center, (center - a).abs()};
}

inline long double circle_intersection_area(const Circle& c1, const Circle& c2) {
    long double d = (c2.c - c1.c).abs();
    if (sgn(d - (c1.r + c2.r)) >= 0) return 0;
    long double rmin = min(c1.r, c2.r);
    if (sgn(d - fabsl(c1.r - c2.r)) <= 0) return M_PIl * rmin * rmin;
    // two circular segments, each sector minus triangle, with half-angle t at its center
    auto segment = [&](long double r, long double other) {
        long double cos_t = clamp((d * d + r * r - other * other) / (2 * d * r), -1.0L, 1.0L);
        long double t = acosl(cos_t);
        return r * r * (t - sinl(t) * cos_t);
    };
    return segment(c1.r, c2.r) + segment(c2.r, c1.r);
}
