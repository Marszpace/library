/**
 * Title: Polygon Tools
 * Description: For a polygon given by its vertices in order (either orientation, no
 *   repeated closing vertex): twice the signed area (positive if counterclockwise),
 *   centroid of the enclosed region, point location by winding number (exact for integer
 *   T), and the part on the left of a directed line.
 * Usage:
 *   T a2 = polygon_area2(poly);              // signed, exact; area = |a2| / 2
 *   PointLD g = polygon_centroid(poly);      // needs nonzero area
 *   int s = point_in_polygon(poly, p);       // 1 inside, 0 on the boundary, -1 outside
 *   vector<PointLD> left = polygon_cut(poly, a, b);   // keep the side left of a -> b
 * Complexity: O(n) each.
 * Notes: point_in_polygon uses the winding number, so a self-intersecting polygon counts
 *   points with nonzero winding as inside. polygon_cut of a non-convex polygon may give a
 *   single polygon with zero-width bridges along the cut line (fine for area).
 */
#pragma once
#include "geometry/lines-segments.h"

template <class T>
T polygon_area2(const vector<Point<T>>& poly) {
    T a = 0;
    for (size_t i = 0, n = poly.size(); i < n; i++) a += poly[i].cross(poly[(i + 1) % n]);
    return a;
}

template <class T>
PointLD polygon_centroid(const vector<Point<T>>& poly) {
    // sum over the fan triangles (0, p_i, p_{i+1}) of centroid * signed area
    PointLD acc(0, 0);
    long double area2 = 0;
    for (size_t i = 0, n = poly.size(); i < n; i++) {
        const auto& p = poly[i];
        const auto& q = poly[(i + 1) % n];
        long double c = (long double)p.cross(q);
        acc = acc + to_real(p + q) * c;
        area2 += c;
    }
    return acc / (3 * area2);
}

template <class T>
int point_in_polygon(const vector<Point<T>>& poly, const Point<T>& p) {
    int n = (int)poly.size(), winding = 0;
    for (int i = 0; i < n; i++) {
        const auto& a = poly[i];
        const auto& b = poly[(i + 1) % n];
        if (on_segment(p, a, b)) return 0;
        // edges crossing the horizontal through p: upward ones with p on their left count +1
        if (sgn(a.y - p.y) <= 0 && sgn(b.y - p.y) > 0 && orientation(a, b, p) > 0) winding++;
        if (sgn(b.y - p.y) <= 0 && sgn(a.y - p.y) > 0 && orientation(a, b, p) < 0) winding--;
    }
    return winding != 0 ? 1 : -1;
}

template <class T>
vector<PointLD> polygon_cut(const vector<Point<T>>& poly, const Point<T>& a, const Point<T>& b) {
    vector<PointLD> res;
    for (size_t i = 0, n = poly.size(); i < n; i++) {
        const auto& cur = poly[i];
        const auto& nxt = poly[(i + 1) % n];
        int oc = orientation(a, b, cur), on = orientation(a, b, nxt);
        if (oc >= 0) res.push_back(to_real(cur));
        if (oc * on < 0) res.push_back(*line_intersection(a, b, cur, nxt));
    }
    return res;
}
