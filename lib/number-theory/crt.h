/**
 * Title: Chinese Remainder Theorem (general moduli)
 * Description: Solves x = r[i] (mod m[i]) for all i; the moduli need not be coprime.
 * Usage:
 *   auto [x, M] = crt({2, 3, 2}, {3, 5, 7});     // x = 23, M = 105
 *   if (M == -1) { no solution }                // otherwise all solutions are x + t*M, 0 <= x < M
 * Complexity: O(k log max m) for k congruences.
 * Notes: M = lcm(m) must fit in a long long (intermediate products use __int128).
 *   Residues may be negative or >= m[i]. With no congruences the answer is {0, 1}.
 */
#pragma once
#include "number-theory/extended-gcd.h"
#include <cassert>

pair<long long, long long> crt(const vector<long long>& r, const vector<long long>& m) {
    assert(r.size() == m.size());
    long long x = 0, M = 1;  // current solution: x mod M
    for (size_t i = 0; i < r.size(); i++) {
        assert(m[i] >= 1);
        long long ri = ((r[i] % m[i]) + m[i]) % m[i];
        // Want x + M*t = ri (mod m[i]), i.e. M*t = ri - x (mod m[i]).
        auto [g, p, q] = ext_gcd(M, m[i]);
        long long diff = ri - x % m[i];
        if (diff % g != 0) return {-1, -1};
        long long step = m[i] / g;
        long long t = (long long)((__int128)(diff / g) % step * (p % step) % step);
        if (t < 0) t += step;
        long long new_M = M * step;  // lcm(M, m[i])
        x = (long long)(((__int128)x + (__int128)M * t) % new_M);
        M = new_M;
    }
    return {x, M};
}
