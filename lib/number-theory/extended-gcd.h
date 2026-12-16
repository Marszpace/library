/**
 * Title: Extended Euclid, Modular Inverse, Linear Congruences
 * Description: ext_gcd(a, b) returns {g, x, y} with a*x + b*y = g = gcd(a, b) >= 0
 *   (|x| <= |b| and |y| <= |a| when both are non-zero). Works for negative inputs.
 *   mod_inverse works for any modulus (not only primes).
 * Usage:
 *   auto [g, x, y] = ext_gcd(a, b);
 *   long long inv = mod_inverse(a, m);           // in [0, m), or -1 if gcd(a, m) != 1
 *   auto [x0, step] = linear_congruence(a, b, m); // all x with a*x = b (mod m) are
 *                                                 // x0 + t*step; {-1, -1} if none
 * Complexity: O(log min(|a|, |b|)).
 */
#pragma once
#include <cassert>

array<long long, 3> ext_gcd(long long a, long long b) {
    // Invariants: old_r = a*old_x + b*old_y and r = a*x + b*y.
    long long old_r = a, r = b, old_x = 1, x = 0, old_y = 0, y = 1;
    while (r != 0) {
        long long q = old_r / r;
        old_r -= q * r, swap(old_r, r);
        old_x -= q * x, swap(old_x, x);
        old_y -= q * y, swap(old_y, y);
    }
    if (old_r < 0) old_r = -old_r, old_x = -old_x, old_y = -old_y;
    return {old_r, old_x, old_y};
}

long long mod_inverse(long long a, long long m) {
    assert(m >= 1);
    auto [g, x, y] = ext_gcd(((a % m) + m) % m, m);
    if (g != 1) return -1;
    return ((x % m) + m) % m;
}

pair<long long, long long> linear_congruence(long long a, long long b, long long m) {
    assert(m >= 1);
    a = ((a % m) + m) % m, b = ((b % m) + m) % m;
    auto [g, x, y] = ext_gcd(a, m);
    if (b % g != 0) return {-1, -1};
    long long step = m / g;
    // a/g * x = 1 (mod m/g), so x0 = x * (b/g) mod (m/g).
    long long x0 = (long long)((__int128)((x % step) + step) % step * (b / g) % step);
    return {x0, step};
}
