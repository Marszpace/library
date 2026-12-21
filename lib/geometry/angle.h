/**
 * Title: Exact Angle
 * Description: An angle as a direction (x, y) != (0, 0) plus a number of full turns:
 *   value = arg(x, y) in [0, 2 pi) + 2 pi turns. Comparisons are exact for integer T, which
 *   makes it safe for angular sweeps that wrap around (e.g. "all angles in [a, a + pi]").
 *   Sum and difference multiply as complex numbers, so magnitudes grow with each one.
 * Usage:
 *   Angle<long long> a(x, y), b(x2, y2, 1);  // b has one extra full turn
 *   a < b;  a == b;  a.half();               // half: 0 for [0, pi), 1 for [pi, 2 pi)
 *   a.rot90();  a.rot180();  a.full_turn();  // add pi/2, pi, 2 pi
 *   a + b;  b - a;                           // exact angle sum / difference (with turns)
 *   auto [from, to] = angular_range(p, q);   // segment pq seen from the origin: to - from
 *                                            // in [0, pi), origin not on the segment
 * Complexity: O(1) each.
 * Notes: For long long, each product squares the magnitude: keep inputs small or use
 *   __int128 when adding angles.
 */
#pragma once
#include "geometry/point.h"

template <class T>
struct Angle {
    T x, y;
    int turns = 0;
    Angle(T x_, T y_, int t = 0) : x(x_), y(y_), turns(t) {}

    int half() const { return sgn(y) < 0 || (sgn(y) == 0 && sgn(x) < 0); }
    Angle rot90() const { return {-y, x, turns + (sgn(y) < 0 && sgn(x) >= 0)}; }
    Angle rot180() const { return {-x, -y, turns + half()}; }
    Angle full_turn() const { return {x, y, turns + 1}; }
    Angle within_turn() const { return {x, y, 0}; }

    bool operator<(const Angle& o) const {
        if (turns != o.turns) return turns < o.turns;
        if (half() != o.half()) return half() < o.half();
        return sgn(x * o.y - y * o.x) > 0;
    }
    bool operator==(const Angle& o) const { return !(*this < o) && !(o < *this); }

    Angle operator+(const Angle& o) const {
        Angle r(x * o.x - y * o.y, x * o.y + y * o.x, turns + o.turns);
        if (r.within_turn() < within_turn()) r.turns++;  // wrapped past 2 pi
        return r;
    }
    Angle operator-(const Angle& o) const {  // this - o
        Angle r(o.x * x + o.y * y, o.x * y - o.y * x, turns - o.turns);
        if (within_turn() < o.within_turn()) r.turns--;
        return r;
    }
};

template <class T>
pair<Angle<T>, Angle<T>> angular_range(const Point<T>& p, const Point<T>& q) {
    Angle<T> a(p.x, p.y), b(q.x, q.y);
    if (sgn(p.cross(q)) < 0) swap(a, b);
    if (b < a) b.turns++;
    return {a, b};
}
