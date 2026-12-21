/**
 * Title: Half-Plane Intersection
 * Description: Each half-plane is the closed left side of a directed line a -> b. Sort by
 *   direction (exactly, for integer T), keep the innermost of equal directions, then
 *   sweep with a deque. A line removes the vertices at either end that lie outside it,
 *   and a final pass trims the two ends against each other.
 * Usage:
 *   vector<pair<Point<long long>, Point<long long>>> hp;   // {a, b}: keep the left of a -> b
 *   hp.push_back({a, b});
 *   // add a big bounding box if the intersection can be unbounded
 *   vector<PointLD> poly = half_plane_intersection(hp);  // CCW vertices, {} if empty
 * Complexity: O(n log n).
 * Notes: The vertex-in-half-plane tests use long double with tolerance GEO_EPS (relative
 *   to the line's length). An intersection of (near-)zero area, such as a single point or a
 *   segment, returns {}. Three lines through one vertex can repeat that vertex.
 */
#pragma once
#include "geometry/lines-segments.h"

template <class T>
vector<PointLD> half_plane_intersection(vector<pair<Point<T>, Point<T>>> hp) {
    auto dir = [](const pair<Point<T>, Point<T>>& l) { return l.second - l.first; };
    auto same_dir = [&](const auto& l1, const auto& l2) {
        return sgn(dir(l1).cross(dir(l2))) == 0 && sgn(dir(l1).dot(dir(l2))) > 0;
    };
    sort(hp.begin(), hp.end(), [&](const auto& l1, const auto& l2) {
        if (!same_dir(l1, l2)) return polar_cmp(dir(l1), dir(l2));
        return orientation(l1.first, l1.second, l2.first) < 0;  // l1 lies inside l2: first
    });
    // keep the first (innermost) line of each direction
    vector<pair<Point<T>, Point<T>>> lines;
    for (auto& l : hp)
        if (lines.empty() || !same_dir(lines.back(), l)) lines.push_back(l);

    auto outside = [&](const pair<Point<T>, Point<T>>& l, const PointLD& p) {
        PointLD d = to_real(dir(l));
        return d.cross(p - to_real(l.first)) / d.abs() < -GEO_EPS;
    };
    auto meet = [](const auto& l1, const auto& l2) {
        return *line_intersection(l1.first, l1.second, l2.first, l2.second);
    };
    int n = (int)lines.size();
    vector<pair<Point<T>, Point<T>>> dq(n);
    vector<PointLD> vert(n);  // vert[i] = meet(dq[i], dq[i + 1])
    int head = 0, tail = 0;   // dq[head, tail)
    for (auto& l : lines) {
        while (tail - head >= 2 && outside(l, vert[tail - 2])) tail--;
        while (tail - head >= 2 && outside(l, vert[head])) head++;
        // parallel to the last kept line means opposite directions (equal ones were merged):
        // everything between them was cut away, so the intersection is empty
        if (tail > head && sgn(dir(dq[tail - 1]).cross(dir(l))) == 0) return {};
        dq[tail++] = l;
        if (tail - head >= 2) vert[tail - 2] = meet(dq[tail - 2], dq[tail - 1]);
    }
    while (tail - head >= 3 && outside(dq[head], vert[tail - 2])) tail--;
    while (tail - head >= 3 && outside(dq[tail - 1], vert[head])) head++;
    if (tail - head < 3) return {};
    vector<PointLD> res(vert.begin() + head, vert.begin() + tail - 1);
    res.push_back(meet(dq[tail - 1], dq[head]));
    long double area2 = 0;  // a degenerate leftover (a point or a segment) is reported as empty
    for (size_t i = 0; i < res.size(); i++) area2 += res[i].cross(res[(i + 1) % res.size()]);
    if (sgn(area2) <= 0) return {};
    return res;
}
