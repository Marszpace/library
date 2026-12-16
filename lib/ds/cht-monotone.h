/**
 * Title: Monotone Convex Hull Trick
 * Description: Lower (or upper) envelope of lines y = a*x + b in a deque, for when lines
 *   arrive sorted by slope: each new slope must be <= all current slopes or >= all of them.
 *   Max = true turns min into max (lines are stored negated).
 * Usage:
 *   MonotoneCHT<long long> cht;             // min; MonotoneCHT<long long, true> for max
 *   cht.add(a, b);
 *   cht.query(x);                           // any x, binary search
 *   cht.query_increasing(x);                // x never decreases over these calls
 *   cht.query_decreasing(x);                // x never increases over these calls
 * Complexity: amortized O(1) per add, O(log n) per query, amortized O(1) per monotone query.
 * Notes: a*x + b must fit in T; the hull test multiplies differences in __int128 (long
 *   double for floating T). query_increasing/decreasing drop lines that can only win on the
 *   other side, so do not mix them with each other. All queries require at least one line.
 */
#pragma once
#include <cassert>

template <class T = long long, bool Max = false>
struct MonotoneCHT {
    struct Line {
        T a, b;
        T operator()(T x) const { return a * x + b; }
    };
    // Internally a lower envelope, slopes strictly decreasing from front to back
    // (the front line wins for small x, the back line for large x).
    deque<Line> dq;

    bool empty() const { return dq.empty(); }
    int size() const { return (int)dq.size(); }

    void add(T a, T b) {
        if (Max) a = -a, b = -b;
        Line l{a, b};
        if (dq.empty() || a <= dq.back().a) push_back(l);
        else {
            assert(a >= dq.front().a);
            push_front(l);
        }
    }

    T query(T x) const {
        assert(!dq.empty());
        int lo = 0, hi = size() - 1;  // first i where line i beats line i + 1 at x
        while (lo < hi) {
            int m = (lo + hi) / 2;
            if (dq[m](x) <= dq[m + 1](x)) hi = m;
            else lo = m + 1;
        }
        return result(dq[lo](x));
    }

    T query_increasing(T x) {
        assert(!dq.empty());
        while (dq.size() >= 2 && dq[0](x) >= dq[1](x)) dq.pop_front();
        return result(dq.front()(x));
    }

    T query_decreasing(T x) {
        assert(!dq.empty());
        while (dq.size() >= 2 && dq.back()(x) >= dq[dq.size() - 2](x)) dq.pop_back();
        return result(dq.back()(x));
    }

private:
    using Wide = conditional_t<is_integral_v<T>, __int128, long double>;

    static T result(T v) { return Max ? -v : v; }

    // Slopes l1.a > l2.a > l3.a: l2 never wins iff l1 and l3 cross at or left of l1 and l2.
    static bool hidden(const Line& l1, const Line& l2, const Line& l3) {
        Wide lhs = (Wide(l3.b) - l1.b) * (Wide(l1.a) - l2.a);
        Wide rhs = (Wide(l2.b) - l1.b) * (Wide(l1.a) - l3.a);
        return lhs <= rhs;
    }

    void push_back(Line l) {
        if (!dq.empty() && dq.back().a == l.a) {
            if (dq.back().b <= l.b) return;
            dq.pop_back();
        }
        while (dq.size() >= 2 && hidden(dq[dq.size() - 2], dq.back(), l)) dq.pop_back();
        dq.push_back(l);
    }

    void push_front(Line l) {
        if (dq.front().a == l.a) {
            if (dq.front().b <= l.b) return;
            dq.pop_front();
        }
        while (dq.size() >= 2 && hidden(l, dq[0], dq[1])) dq.pop_front();
        dq.push_front(l);
    }
};
