/**
 * Title: Modular Square Root (Tonelli-Shanks)
 * Description: x with x^2 = a (mod p) for a prime p, or -1 if a is a non-residue. Writes
 *   p - 1 = q 2^s and repairs a first guess a^((q+1)/2) inside the 2-power subgroup.
 * Usage:
 *   long long x = mod_sqrt(a, p);     // the smaller root in [0, p); the other is p - x
 * Complexity: O(log^2 p) multiplications.
 * Notes: p must be prime (any size up to 2^63). The non-residue is found by trying 2, 3, ...
 */
#pragma once
#include "number-theory/mod-mul-64.h"

inline long long mod_sqrt(ull a, ull p) {
    a %= p;
    if (a == 0 || p == 2) return (long long)a;
    if (mod_pow(a, (p - 1) / 2, p) != 1) return -1;  // Euler's criterion
    ull x;
    if (p % 4 == 3) {
        x = mod_pow(a, (p + 1) / 4, p);
    } else {
        ull q = p - 1;
        int s = 0;
        while (q % 2 == 0) q /= 2, s++;
        ull z = 2;
        while (mod_pow(z, (p - 1) / 2, p) != p - 1) z++;
        // invariant: x^2 = a t, t has order dividing 2^m, c has order exactly 2^m
        ull c = mod_pow(z, q, p), t = mod_pow(a, q, p);
        x = mod_pow(a, (q + 1) / 2, p);
        int m = s;
        while (t != 1) {
            int i = 0;
            for (ull u = t; u != 1; u = mod_mul(u, u, p)) i++;  // order of t is 2^i
            ull b = c;
            for (int j = 0; j < m - i - 1; j++) b = mod_mul(b, b, p);
            x = mod_mul(x, b, p), c = mod_mul(b, b, p), t = mod_mul(t, c, p), m = i;
        }
    }
    return (long long)min(x, p - x);
}
