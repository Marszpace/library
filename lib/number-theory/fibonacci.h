/**
 * Title: Fibonacci Numbers mod m and the Pisano Period
 * Description: fib_pair(n, m) = {F_n, F_{n+1}} mod m by fast doubling (F_0 = 0, F_1 = 1):
 *   F_2k = F_k (2 F_{k+1} - F_k), F_2k+1 = F_k^2 + F_{k+1}^2. pisano_period(m) is the period
 *   of F mod m: the lcm over prime powers p^e || m of pi(p^e), which divides
 *   p^(e-1) pi(p) with pi(p) | p - 1 (p = +-1 mod 5), | 2 (p + 1) (p = +-2 mod 5), pi(2) = 3,
 *   pi(5) = 20. The candidate is reduced prime by prime, so no conjecture is assumed.
 * Usage:
 *   auto [f, g] = fib_pair(n, m);        // any m >= 1 (64-bit)
 *   unsigned long long fn = fib(n, m);
 *   unsigned long long pi = pisano_period(m);   // pi <= 6 m; m <= ~3e18 so it fits
 * Complexity: fib O(log n); pisano_period factorizes m and p - 1 / p + 1 (Pollard rho),
 *   then O(log^2) fib calls per prime factor.
 */
#pragma once
#include "number-theory/pollard-rho.h"

pair<ull, ull> fib_pair(ull n, ull m) {
    auto add = [&](ull x, ull y) { return x >= m - y ? x - (m - y) : x + y; };  // no overflow
    ull a = 0, b = 1 % m;  // {F_k, F_{k+1}} for k = the bits of n read so far
    for (int bit = 63; bit >= 0; bit--) {
        ull c = mod_mul(a, add(add(b, b), a == 0 ? 0 : m - a), m);  // F_2k
        ull d = add(mod_mul(a, a, m), mod_mul(b, b, m));                 // F_2k+1
        a = c, b = d;
        if (n >> bit & 1) {
            ull e = add(a, b);
            a = b, b = e;
        }
    }
    return {a, b};
}

ull fib(ull n, ull m) { return fib_pair(n, m).first; }

ull pisano_period(ull m) {
    ull res = 1;
    for (auto [p, e] : prime_factor_counts(m)) {
        ull pe = 1;
        for (int i = 0; i < e; i++) pe *= p;
        ull cand = p == 2 ? 3 : p == 5 ? 20 : (p % 5 == 1 || p % 5 == 4) ? p - 1 : 2 * (p + 1);
        vector<pair<ull, int>> fs = prime_factor_counts(cand);
        if (e > 1) {
            cand *= pe / p;
            fs.push_back({p, e - 1});
        }
        auto is_period = [&](ull t) { return fib_pair(t, pe) == pair<ull, ull>{0, 1 % pe}; };
        for (auto [q, cnt] : fs)  // the period divides cand: strip each prime while it stays one
            for (int i = 0; i < cnt && cand % q == 0 && is_period(cand / q); i++) cand /= q;
        res = res / gcd(res, cand) * cand;
    }
    return res;
}
