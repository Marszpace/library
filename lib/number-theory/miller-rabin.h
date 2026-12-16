/**
 * Title: Miller-Rabin Primality Test
 * Description: Deterministic primality test for every n < 2^64, using a fixed set of 7
 *   bases known to have no strong pseudoprime below 2^64.
 * Usage:
 *   is_prime(1000000007);       // true
 *   is_prime(n);                // n: unsigned long long, any value (0 and 1 are not prime)
 * Complexity: O(7 log n) modular multiplications.
 * Source: bases from Jim Sinclair (https://miller-rabin.appspot.com).
 */
#pragma once
#include "number-theory/mod-mul-64.h"

bool is_prime(ull n) {
    if (n < 2) return false;
    for (ull p : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37}) {
        if (n % p == 0) return n == p;
    }
    // n - 1 = d * 2^s with d odd.
    int s = __builtin_ctzll(n - 1);
    ull d = (n - 1) >> s;
    for (ull a : {2, 325, 9375, 28178, 450775, 9780504, 1795265022}) {
        ull x = mod_pow(a, d, n);  // a % n == 0 is possible: then x == 0, skip the base
        if (x == 0 || x == 1 || x == n - 1) continue;
        bool composite = true;
        for (int i = 1; i < s && composite; i++) {
            x = mod_mul(x, x, n);
            if (x == n - 1) composite = false;
        }
        if (composite) return false;
    }
    return true;
}
