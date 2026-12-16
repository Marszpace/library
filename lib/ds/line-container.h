/**
 * Title: Line Container (dynamic convex hull trick)
 * Description: Set of lines y = a*x + b, added in any order, with "min (or max) at x"
 *   queries for any x. Keeps only the lines on the lower (upper) envelope, sorted by slope.
 *   Max = true turns min into max (lines are stored negated).
 * Usage:
 *   LineContainer<long long> hull;          // min; LineContainer<long long, true> for max
 *   hull.add(a, b);
 *   hull.query(x);                          // requires !hull.empty()
 * Complexity: amortized O(log n) per add, O(log n) per query.
 * Notes: integer T must hold a*x + b and the differences b1 - b2, a1 - a2 of stored lines.
 *   Works for floating T too (breakpoints become real numbers).
 * Source: the KACTL LineContainer idea (each line stores where its turn on the hull ends).
 */
#pragma once
#include <cassert>

template <class T = long long, bool Max = false>
struct LineContainer {
    static constexpr T INF =
        is_floating_point_v<T> ? numeric_limits<T>::infinity() : numeric_limits<T>::max();

    struct Line {
        T a, b;
        mutable T end;  // the line is the maximum for x in (previous line's end, end]
        bool operator<(const Line& o) const { return a < o.a; }
        bool operator<(T x) const { return end < x; }
    };

    // Internally an upper envelope (max), lines sorted by increasing slope.
    multiset<Line, less<>> hull;

    bool empty() const { return hull.empty(); }
    int size() const { return (int)hull.size(); }

    void add(T a, T b) {
        if (!Max) a = -a, b = -b;
        auto cur = hull.insert({a, b, 0});
        while (set_end(cur, next(cur))) hull.erase(next(cur));  // later lines now hidden
        if (cur == hull.begin()) return;
        auto prv = prev(cur);
        if (set_end(prv, cur)) {  // the new line is hidden itself
            set_end(prv, hull.erase(cur));
            return;
        }
        while (prv != hull.begin()) {  // earlier lines now hidden
            auto before = prev(prv);
            if (before->end < prv->end) break;
            set_end(before, hull.erase(prv));
            prv = before;
        }
    }

    T query(T x) const {
        assert(!hull.empty());
        auto it = hull.lower_bound(x);
        T v = it->a * x + it->b;
        return Max ? v : -v;
    }

private:
    using It = typename multiset<Line, less<>>::iterator;

    static T div_floor(T p, T q) {
        if constexpr (is_floating_point_v<T>) return p / q;
        else return p / q - ((p % q != 0) && ((p < 0) != (q < 0)));
    }

    // Sets x->end to where x stops beating its successor y; true if y is never on top.
    bool set_end(It x, It y) {
        if (y == hull.end()) {
            x->end = INF;
            return false;
        }
        if (x->a == y->a) x->end = x->b > y->b ? INF : -INF;
        else x->end = div_floor(y->b - x->b, x->a - y->a);
        return x->end >= y->end;
    }
};
