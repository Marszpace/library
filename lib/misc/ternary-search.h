/**
 * Title: Ternary Search / Golden-Section Search
 * Description: Minimum of a unimodal function.
 *   Integers: f strictly decreasing, then strictly increasing, on [lo, hi)
 *   (equal values are allowed only at the minimum). Binary search on f(m) < f(m + 1).
 *   Reals: golden-section search on [lo, hi]; f must be unimodal (strictly on each side).
 * Usage:
 *   long long x = ternary_search_min(0LL, n, [&](long long i) { return cost(i); });
 *   double t = golden_section_min(-1e9, 1e9, [&](double v) { return dist(v); });
 *   For a maximum, minimize -f.
 * Complexity: integers O(log(hi - lo)) calls of f; reals iters + 1 calls (default 200).
 * Notes: Returns an argmin, not the minimum value. The integer version needs hi > lo.
 *   With plateaus away from the minimum, ternary search is wrong: use another method.
 */
#pragma once
#include "misc/binary-search.h"
#include <cassert>

template <class T, class F>
T ternary_search_min(T lo, T hi, F f) {
    assert(lo < hi);
    // First m in [lo, hi - 1) with f(m) < f(m + 1); hi - 1 if f keeps decreasing.
    T l = lo, r = hi - 1;
    while (l < r) {
        T mid = midpoint_floor(l, r);
        if (f(mid) < f(mid + 1)) {
            r = mid;
        } else {
            l = mid + 1;
        }
    }
    return l;
}

template <class F>
double golden_section_min(double lo, double hi, F f, int iters = 200) {
    const double r = (sqrt(5.0) - 1) / 2;  // 1 / golden ratio
    double x1 = hi - r * (hi - lo), x2 = lo + r * (hi - lo);
    auto f1 = f(x1), f2 = f(x2);
    // Each step keeps one interior point and its value, so f is called once per step.
    for (int it = 0; it < iters; it++) {
        if (f1 < f2) {
            hi = x2;
            x2 = x1, f2 = f1;
            x1 = hi - r * (hi - lo), f1 = f(x1);
        } else {
            lo = x1;
            x1 = x2, f1 = f2;
            x2 = lo + r * (hi - lo), f2 = f(x2);
        }
    }
    return (lo + hi) / 2;
}
