/**
 * Title: 64-bit Modular Multiplication and Power
 * Description: a * b mod m and a^e mod m for any modulus m < 2^64, through unsigned __int128.
 * Usage:
 *   mod_mul(a, b, m);   mod_pow(a, e, m);     // a, b, e: unsigned long long, m >= 1
 * Complexity: mod_mul O(1) (one 128-bit division); mod_pow O(log e).
 * Notes: Inputs a, b need not be reduced. mod_pow(x, 0, 1) == 0.
 */
#pragma once

using ull = unsigned long long;

ull mod_mul(ull a, ull b, ull m) { return (ull)((unsigned __int128)a * b % m); }

ull mod_pow(ull a, ull e, ull m) {
    ull res = 1 % m;
    for (a %= m; e > 0; e >>= 1) {
        if (e & 1) res = mod_mul(res, a, m);
        a = mod_mul(a, a, m);
    }
    return res;
}
