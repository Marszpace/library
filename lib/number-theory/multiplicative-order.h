/**
 * Title: Multiplicative Order
 * Description: Smallest k >= 1 with a^k = 1 (mod m), for gcd(a, m) = 1. Starts from phi(m)
 *   and divides out each prime factor while the power stays 1.
 * Usage:
 *   ull k = multiplicative_order(a, m);
 * Complexity: factoring m and phi(m) (Pollard rho) plus O(log^2 m) multiplications.
 */
#pragma once
#include "number-theory/pollard-rho.h"
#include <cassert>

inline ull multiplicative_order(ull a, ull m) {
    assert(m >= 1 && gcd(a % m, m) == 1);
    ull ord = euler_phi(m);
    for (auto [q, e] : prime_factor_counts(ord))
        for (int i = 0; i < e && mod_pow(a, ord / q, m) == 1; i++) ord /= q;
    return ord;
}
