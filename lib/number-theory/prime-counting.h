/**
 * Title: Prime Counting and Prime Sums (Lucy DP)
 * Description: For a completely multiplicative g, lucy_prime_sums computes
 *   S(v) = sum of g(p) over primes p <= v, for every v in Q_n = {floor(n / i)}. It starts
 *   from S(v) = sum_{2 <= i <= v} g(i) and sieves out each prime p <= sqrt n:
 *   S(v) -= g(p) (S(v / p) - S(p - 1)) for v >= p^2. Sums of f(p) for a polynomial f are
 *   linear combinations of tables for g(i) = i^k.
 * Usage:
 *   long long pi = prime_count(n);                       // n up to ~1e12
 *   auto cnt = lucy_prime_sums<long long>(n, [](long long v) { return v - 1; },
 *                                         [](long long) { return 1LL; });
 *   cnt[v];   // pi(v) for v in Q_n
 *   auto sum = lucy_prime_sums<mint>(n,   // sum of primes, mod
 *       [](long long v) { return mint((__int128)v * (v + 1) / 2) - 1; },
 *       [](long long p) { return mint(p); });
 * Complexity: O(n^(3/4) / log n) time, O(sqrt n) memory. n = 1e11 takes ~0.3 s.
 */
#pragma once
#include "number-theory/quotient-table.h"

template <class T, class Prefix, class G>
QuotientTable<T> lucy_prime_sums(long long n, Prefix prefix, G g) {
    QuotientTable<T> s(n);
    for (long long v : s.keys()) s[v] = prefix(v);  // sum_{2 <= i <= v} g(i)
    long long sq = s.sq, hi_n = (long long)s.hi.size() - 1;
    vector<bool> composite(sq + 1);
    for (long long p = 2; p <= sq; p++) {
        if (composite[p]) continue;
        for (long long q = p * p; q <= sq; q += p) composite[q] = true;
        // Remove the numbers whose smallest prime factor is p: g(p) * (those of v / p with
        // smallest prime factor >= p). Here s.lo[p - 1] = sum over the primes below p.
        T gp = g(p), below = s.lo[p - 1];
        long long pp = p * p;
        for (long long i = 1; i <= min(hi_n, n / pp); i++) {  // v = n / i, ascending i
            long long d = i * p;  // v / p = n / d
            s.hi[i] -= gp * ((d <= hi_n ? s.hi[d] : s.lo[n / d]) - below);
        }
        for (long long v = sq; v >= pp; v--) s.lo[v] -= gp * (s.lo[v / p] - below);
    }
    return s;
}

long long prime_count(long long n) {
    if (n < 2) return 0;
    auto s = lucy_prime_sums<long long>(n, [](long long v) { return v - 1; },
                                        [](long long) { return 1LL; });
    return s[n];
}
