/**
 * Title: Power Tower modulo m (Generalized Euler)
 * Description: a[0]^(a[1]^(...^a[k-1])) mod m and tetration a^^b mod m (0^0 = 1). If the
 *   exponent E is at least the largest prime exponent in m (true when E is huge),
 *   a^E = a^(E mod phi(m) + phi(m)) (mod m), even when gcd(a, m) > 1. Exact values of
 *   the upper parts of the tower, capped at 2^62, decide which case applies.
 * Usage:
 *   ull v = power_tower({2, 3, 2}, m);     // 2^(3^2) mod m; an empty tower is 1
 *   ull w = tetration(a, b, m);            // a^a^...^a (b copies) mod m
 * Complexity: O(k) plus O(log m) levels of phi, each factoring a number (Pollard rho).
 */
#pragma once
#include "number-theory/pollard-rho.h"

inline ull power_tower(const vector<ull>& a, ull m) {
    int k = (int)a.size();
    const ull CAP = 1ULL << 62;
    // capped[i] = min(a[i] ^ a[i+1] ^ ... , CAP), capped[k] = 1 (empty tower)
    vector<ull> capped(k + 1, 1);
    for (int i = k - 1; i >= 0; i--) {
        ull b = a[i], e = capped[i + 1], v = 1;
        if (b == 0) v = e == 0 ? 1 : 0;
        else if (b >= 2)
            for (ull j = 0; j < e && v < CAP; j++) v = v > CAP / b ? CAP : min(CAP, v * b);
        capped[i] = v;
    }
    auto rec = [&](auto&& self, int i, ull mod) -> ull {
        if (mod == 1) return 0;
        if (i == k) return 1;
        ull e = capped[i + 1];
        if (e < CAP) return mod_pow(a[i], e, mod);
        ull ph = euler_phi(mod);
        return mod_pow(a[i], self(self, i + 1, ph) + ph, mod);
    };
    return rec(rec, 0, m);
}

inline ull tetration(ull a, ull b, ull m) {
    // only the first ~2 log2(m) levels and the parity of b matter (phi reaches 1 by then)
    ull h = b <= 200 ? b : 200 + b % 2;
    return power_tower(vector<ull>(h, a), m);
}
