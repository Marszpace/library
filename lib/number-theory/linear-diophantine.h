/**
 * Title: Linear Diophantine Equations in Two Variables
 * Description: All integer solutions of a x + b y = c are (x + k dx, y + k dy), k in Z, with
 *   dx = b / g, dy = -a / g (g = gcd(a, b)), normalized so dx > 0, or dx = 0 and dy > 0.
 *   diophantine_k_range restricts to a box: the k with x in [xl, xr) and y in [yl, yr)
 *   form a half-open range. count_nonneg_le counts (x, y) >= 0 with a x + b y <= c.
 * Usage:
 *   auto sol = solve_diophantine(a, b, c);   // optional<DiophantineSolution>; (a, b) != 0
 *   auto [x, y, dx, dy] = *sol;               // x in [0, dx) when dx > 0
 *   auto [klo, khi] = diophantine_k_range(*sol, xl, xr, yl, yr);  // empty: klo == khi
 *   long long cnt = count_diophantine(a, b, c, xl, xr, yl, yr);
 *   long long cnt2 = count_diophantine(a, b, c, 0, (long long)4e18, 0, (long long)4e18);
 *   long long le = count_nonneg_le(a, b, c);  // a, b >= 1; the count must fit
 * Complexity: O(log min(|a|, |b|)); count_nonneg_le O(log max(a, b)).
 * Notes: |a|, |b|, |c| <= 1e18 and box bounds within +-4e18, so every k bound fits.
 */
#pragma once
#include "number-theory/extended-gcd.h"
#include "number-theory/floor-sum.h"
#include <cassert>

struct DiophantineSolution {
    long long x, y, dx, dy;
};

optional<DiophantineSolution> solve_diophantine(long long a, long long b, long long c) {
    assert(a != 0 || b != 0);
    auto [g, s, t] = ext_gcd(a, b);  // a s + b t = g
    if (c % g != 0) return nullopt;
    long long dx = b / g, dy = -a / g;
    if (dx < 0 || (dx == 0 && dy < 0)) dx = -dx, dy = -dy;
    if (dx == 0) return DiophantineSolution{c / a, 0, 0, dy};  // b == 0: y is free
    // x = s c / g reduced mod dx, then y from the equation (exact division).
    long long x = (long long)(((__int128)s * (c / g) % dx + dx) % dx);
    long long y = (long long)(((__int128)c - (__int128)a * x) / b);
    return DiophantineSolution{x, y, dx, dy};
}

pair<long long, long long> diophantine_k_range(const DiophantineSolution& sol, long long xl,
                                               long long xr, long long yl, long long yr) {
    using i128 = __int128;
    auto fdiv = [](i128 p, i128 q) { return p / q - ((p % q != 0) && ((p < 0) != (q < 0))); };
    const i128 INF = (i128)1 << 100;
    i128 lo = -INF, hi = INF;
    // Intersect with lo_v <= v + k d < hi_v.
    auto restrict_to = [&](i128 v, i128 d, i128 lo_v, i128 hi_v) {
        if (d == 0) {
            if (!(lo_v <= v && v < hi_v)) lo = hi = 0;
        } else if (d > 0) {
            lo = max(lo, -fdiv(v - lo_v, d)), hi = min(hi, -fdiv(v - hi_v, d));  // ceil
        } else {
            lo = max(lo, fdiv(v - hi_v, -d) + 1), hi = min(hi, fdiv(v - lo_v, -d) + 1);
        }
    };
    restrict_to(sol.x, sol.dx, xl, xr);
    restrict_to(sol.y, sol.dy, yl, yr);
    if (lo >= hi) return {0, 0};
    return {(long long)lo, (long long)hi};  // finite: dx and dy are not both 0
}

long long count_diophantine(long long a, long long b, long long c, long long xl, long long xr,
                            long long yl, long long yr) {
    auto sol = solve_diophantine(a, b, c);
    if (!sol) return 0;
    auto [lo, hi] = diophantine_k_range(*sol, xl, xr, yl, yr);
    return hi - lo;
}

// Number of (x, y) with x, y >= 0 and a x + b y <= c: sum over x of floor((c - a x) / b) + 1.
long long count_nonneg_le(long long a, long long b, long long c) {
    assert(a >= 1 && b >= 1);
    if (c < 0) return 0;
    long long n = c / a + 1;
    return floor_sum(n, b, -a, c) + n;
}
