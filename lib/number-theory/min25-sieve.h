/**
 * Title: Min_25 Sieve (Prefix Sum of a Multiplicative Function)
 * Description: sum_{i=1}^{n} f(i) for a multiplicative f, given f on prime powers and the
 *   prime part prime_f[v] = sum of f(p) over primes p <= v for v in Q_n (from Lucy DP, as a
 *   combination of prime-counting tables). With S(x, j) = sum of f(i) over 2 <= i <= x whose
 *   smallest prime factor is >= the j-th prime p_j:
 *   S(x, j) = (primes in [p_j, x]) + sum_{k >= j, p_k^2 <= x} sum_{e >= 1, p_k^(e+1) <= x}
 *             f(p_k^e) S(x / p_k^e, k + 1) + f(p_k^(e+1)).
 * Usage:
 *   // f(p^e) = a e + b p: prime part a + b p
 *   auto cnt = lucy_prime_sums<mint>(n, [](long long v) { return mint(v - 1); },
 *                                    [](long long) { return mint(1); });
 *   auto sum = lucy_prime_sums<mint>(n, [](long long v) { return mint((__int128)v * (v + 1) / 2) - 1; },
 *                                    [](long long p) { return mint(p); });
 *   QuotientTable<mint> pf(n);
 *   for (long long v : pf.keys()) pf[v] = a * cnt[v] + b * sum[v];
 *   mint total = min25_sum(n, pf, [&](long long p, int e, long long pe) { return a * e + b * p; });
 * Complexity: about O(n^(3/4) / log n) in practice (n = 1e11 in ~1 s); O(sqrt n) memory.
 */
#pragma once
#include "number-theory/quotient-table.h"

template <class T, class FPE>
T min25_sum(long long n, const QuotientTable<T>& prime_f, FPE f_pe) {
    long long sq = prime_f.sq;
    vector<long long> primes;
    vector<bool> composite(sq + 1);
    for (long long p = 2; p <= sq; p++) {
        if (composite[p]) continue;
        primes.push_back(p);
        for (long long q = p * p; q <= sq; q += p) composite[q] = true;
    }
    // S(x, j): numbers in [2, x] with smallest prime factor >= primes[j].
    auto S = [&](auto&& self, long long x, int j) -> T {
        T below = j == 0 ? T(0) : prime_f[primes[j - 1]];  // primes before primes[j]
        T res = prime_f[x] - below;  // the primes in [primes[j], x]
        for (int k = j; k < (int)primes.size() && primes[k] * primes[k] <= x; k++) {
            long long p = primes[k], pe = p;
            for (int e = 1; pe <= x / p; e++, pe *= p)  // p^(e+1) <= x
                res += f_pe(p, e, pe) * self(self, x / pe, k + 1) + f_pe(p, e + 1, pe * p);
        }
        return res;
    };
    if (n < 2) return T(1);  // f(1) = 1
    return S(S, n, 0) + T(1);
}
