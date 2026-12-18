/**
 * Title: Primitive Root
 * Description: Smallest generator of the multiplicative group modulo m. One exists iff
 *   m is 1, 2, 4, p^k or 2 p^k (p an odd prime); g generates iff gcd(g, m) = 1 and
 *   g^(phi/q) != 1 for every prime q dividing phi(m).
 * Usage:
 *   long long g = primitive_root(m);      // -1 if none; m up to ~1e18 (0 for m = 1)
 * Complexity: factoring m and phi(m), then O(log^2 m) per candidate; the smallest primitive
 *   root is small in practice.
 */
#pragma once
#include "number-theory/pollard-rho.h"

inline long long primitive_root(ull m) {
    if (m <= 4) return m == 1 ? 0 : (long long)(m - 1);  // 2 -> 1, 3 -> 2, 4 -> 3
    ull odd = m % 2 == 0 ? m / 2 : m;
    if (odd % 2 == 0 || prime_factor_counts(odd).size() != 1) return -1;
    ull phi = euler_phi(m);
    auto qs = prime_factor_counts(phi);
    for (ull g = 2;; g++) {
        if (gcd(g, m) != 1) continue;
        bool ok = true;
        for (auto [q, e] : qs) ok = ok && mod_pow(g, phi / q, m) != 1;
        if (ok) return (long long)g;
    }
}
