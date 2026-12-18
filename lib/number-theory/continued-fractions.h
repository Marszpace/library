/**
 * Title: Continued Fractions and Best Rational Approximation
 * Description: continued_fraction(p, q) gives [a0; a1, ..., ak] = p / q (a0 = floor, the
 *   rest >= 1, and ak >= 2 when k >= 1). convergents(a) gives h_i / k_i for each prefix.
 *   limit_denominator(p, q, n) is the fraction with denominator <= n closest to p / q
 *   (ties: smaller denominator, then smaller value); it is the last convergent within the
 *   bound or the largest semiconvergent after it.
 * Usage:
 *   vector<long long> a = continued_fraction(p, q);   // q >= 1, any sign of p
 *   vector<pair<long long, long long>> c = convergents(a);   // {num, den}, den >= 1
 *   auto [x, y] = limit_denominator(p, q, n);   // n >= 1, gcd(x, y) = 1
 * Complexity: O(log min(|p|, q)).
 * Notes: |p|, q <= 1e18; convergents then fit. limit_denominator also needs |p / q| n + 1
 *   to fit in long long.
 */
#pragma once
#include <cassert>

vector<long long> continued_fraction(long long p, long long q) {
    assert(q >= 1);
    vector<long long> a;
    while (q != 0) {
        long long t = p / q - (p % q < 0);  // floor
        a.push_back(t);
        p -= t * q, swap(p, q);  // p / q = t + 1 / (q / (p - t q))
    }
    return a;
}

vector<pair<long long, long long>> convergents(const vector<long long>& a) {
    vector<pair<long long, long long>> res;
    long long h0 = 0, k0 = 1, h1 = 1, k1 = 0;  // h_{-2}/k_{-2} = 0/1, h_{-1}/k_{-1} = 1/0
    for (long long t : a) {
        long long h2 = t * h1 + h0, k2 = t * k1 + k0;
        res.push_back({h2, k2});
        h0 = h1, k0 = k1, h1 = h2, k1 = k2;
    }
    return res;
}

pair<long long, long long> limit_denominator(long long p, long long q, long long n) {
    assert(q >= 1 && n >= 1);
    using i128 = __int128;
    long long h0 = 0, k0 = 1, h1 = 1, k1 = 0, num = p, den = q;
    while (den != 0) {
        long long t = num / den - (num % den < 0);
        if ((i128)t * k1 + k0 > n) break;
        long long h2 = t * h1 + h0, k2 = t * k1 + k0;
        h0 = h1, k0 = k1, h1 = h2, k1 = k2;
        num -= t * den, swap(num, den);
    }
    if (den == 0) return {h1, k1};  // p / q itself fits (reduced)
    // Best is the last convergent h1/k1 or the largest semiconvergent below n.
    long long t = (n - k0) / k1;
    long long hs = h0 + t * h1, ks = k0 + t * k1;
    // Compare |hs/ks - p/q| with |h1/k1 - p/q| exactly.
    i128 ds = (i128)hs * q - (i128)p * ks, d1 = (i128)h1 * q - (i128)p * k1;
    if (ds < 0) ds = -ds;
    if (d1 < 0) d1 = -d1;
    i128 lhs = d1 * ks, rhs = ds * k1;  // |h1/k1 - p/q| vs |hs/ks - p/q|, times q k1 ks
    bool take_h1 = lhs != rhs ? lhs < rhs
                   : k1 != ks ? k1 < ks
                              : (i128)h1 * ks < (i128)hs * k1;
    return take_h1 ? pair{h1, k1} : pair{hs, ks};
}
