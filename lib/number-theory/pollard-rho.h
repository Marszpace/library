/**
 * Title: Pollard's Rho Factorization
 * Description: Factorizes any n < 2^64: small primes by trial division, then Pollard's rho
 *   (Brent's cycle finding, gcds batched over 128 steps) with Miller-Rabin to stop.
 * Usage:
 *   factorize(360);              // {2, 2, 2, 3, 3, 5}: primes with multiplicity, sorted
 *   prime_factor_counts(360);    // {{2, 3}, {3, 2}, {5, 1}}
 *   divisors(12);                // {1, 2, 3, 4, 6, 12}, sorted
 *   euler_phi(12);               // 4
 *   find_divisor(n);             // some d with 1 < d < n, for composite n
 * Complexity: expected O(n^(1/4)) multiplications per prime factor; divisors adds
 *   O(d(n) log d(n)) (d(n) <= 103680 for n < 2^64).
 * Notes: factorize(0) and factorize(1) return {}. Randomized, but the result is exact.
 */
#pragma once
#include "number-theory/miller-rabin.h"
#include <cassert>

// A nontrivial divisor of composite n.
ull find_divisor(ull n) {
    assert(n > 3 && !is_prime(n));
    if (n % 2 == 0) return 2;
    static mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
    const ull batch = 128;
    while (true) {
        ull c = rng() % (n - 1) + 1;
        auto f = [&](ull x) {  // x^2 + c mod n, without overflowing x^2 mod n + c
            ull y = mod_mul(x, x, n) + c;
            return (y < c || y >= n) ? y - n : y;
        };
        auto dist = [](ull a, ull b) { return a > b ? a - b : b - a; };
        // Brent: x is fixed at step 2^k, y runs 2^k more steps; q collects products of |x - y|.
        ull x = rng() % n, y = x, saved = y, g = 1, q = 1;
        for (ull len = 1; g == 1; len <<= 1) {
            x = y;
            for (ull i = 0; i < len; i++) y = f(y);
            for (ull done = 0; done < len && g == 1; done += batch) {
                saved = y;
                for (ull i = 0; i < min(batch, len - done); i++) {
                    y = f(y);
                    q = mod_mul(q, dist(x, y), n);
                }
                g = gcd(q, n);
            }
        }
        if (g == n) {  // the batch overshot: replay it one step at a time
            do {
                saved = f(saved);
                g = gcd(dist(x, saved), n);
            } while (g == 1);
        }
        if (g != n) return g;  // otherwise retry with another c
    }
}

vector<ull> factorize(ull n) {
    vector<ull> res;
    for (ull p = 2; p < 100 && p * p <= n; p++) {
        while (n % p == 0) res.push_back(p), n /= p;
    }
    // Remaining factors are >= 100; split recursively.
    auto rec = [&](auto&& self, ull m) -> void {
        if (m == 1) return;
        if (is_prime(m)) {
            res.push_back(m);
            return;
        }
        ull d = find_divisor(m);
        self(self, d);
        self(self, m / d);
    };
    if (n > 1) rec(rec, n);
    sort(res.begin(), res.end());
    return res;
}

vector<pair<ull, int>> prime_factor_counts(ull n) {
    vector<pair<ull, int>> res;
    for (ull p : factorize(n)) {
        if (!res.empty() && res.back().first == p) res.back().second++;
        else res.push_back({p, 1});
    }
    return res;
}

vector<ull> divisors(ull n) {
    if (n == 0) return {};
    vector<ull> res = {1};
    for (auto [p, e] : prime_factor_counts(n)) {
        int sz = (int)res.size();
        ull pk = 1;
        for (int k = 1; k <= e; k++) {
            pk *= p;
            for (int i = 0; i < sz; i++) res.push_back(res[i] * pk);
        }
    }
    sort(res.begin(), res.end());
    return res;
}

ull euler_phi(ull n) {  // n >= 1
    ull res = n;
    for (auto [p, e] : prime_factor_counts(n)) res = res / p * (p - 1);
    return res;
}
