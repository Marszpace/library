/**
 * Title: Integer k-th Root
 * Description: floor(a^(1/k)) exactly for 64-bit a: a floating-point estimate, then
 *   corrected by exact overflow-safe comparisons of x^k with a.
 * Usage:
 *   unsigned long long r = kth_root_floor(a, k);   // k >= 1, any a < 2^64
 * Complexity: O(k) (a few exact checks of x^k).
 */
#pragma once
#include <cassert>

using ull = unsigned long long;

ull kth_root_floor(ull a, int k) {
    assert(k >= 1);
    if (k == 1 || a <= 1) return a;
    if (k >= 64) return 1;  // 2^k > a >= 2
    auto pow_le = [&](ull x) {  // x^k <= a, without overflow
        ull r = 1;
        for (int i = 0; i < k; i++) {
            if (r > a / x) return false;
            r *= x;
        }
        return true;
    };
    ull x = (ull)powl((long double)a, 1.0L / k);  // off by at most a little either way
    x = max<ull>(x, 1);
    while (x > 1 && !pow_le(x)) x--;
    while (pow_le(x + 1)) x++;  // x < 2^32 since k >= 2, so x + 1 cannot overflow
    return x;
}
