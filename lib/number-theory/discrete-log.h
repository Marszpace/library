/**
 * Title: Discrete Logarithm (Baby-Step Giant-Step)
 * Description: Smallest k >= 0 with x^k = y (mod m), any m (0^0 = 1). While gcd(x, m) > 1,
 *   one factor x is peeled off (k*x^t = y with smaller m); then x is invertible and
 *   baby steps y x^j (j < n) meet giant steps k x^(i n), n = ceil(sqrt m).
 * Usage:
 *   long long k = discrete_log(x, y, m);    // -1 if no solution
 * Complexity: O(sqrt(m) log m) time, O(sqrt m) memory. Practical for m up to ~1e12.
 */
#pragma once
#include "number-theory/mod-mul-64.h"

inline long long discrete_log(ull x, ull y, ull m) {
    if (m == 1) return 0;
    x %= m, y %= m;
    ull k = 1;  // solve k * x^t = y (mod m), answer = add + t
    long long add = 0;
    for (ull g; (g = gcd(x, m)) > 1;) {
        if (y == k) return add;
        if (y % g) return -1;
        y /= g, m /= g, add++;
        k = mod_mul(k, x / g, m);
    }
    if (m == 1 || y == k % m) return add;
    ull n = (ull)sqrtl((long double)m) + 1;
    vector<pair<ull, ull>> baby(n);  // (y x^j, j)
    ull cur = y;
    for (ull j = 0; j < n; j++) baby[j] = {cur, j}, cur = mod_mul(cur, x, m);
    sort(baby.begin(), baby.end());
    ull step = mod_pow(x, n, m);
    cur = k % m;
    for (ull i = 1; i <= n; i++) {
        cur = mod_mul(cur, step, m);
        // largest j with y x^j = k x^(i n) gives the smallest t = i n - j in this block
        auto it = upper_bound(baby.begin(), baby.end(), pair<ull, ull>{cur, ~0ULL});
        if (it != baby.begin() && prev(it)->first == cur) return add + (long long)(i * n - prev(it)->second);
    }
    return -1;
}
