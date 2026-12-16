/**
 * Title: Linear Sieve
 * Description: Smallest prime factor of every x <= n in O(n), giving O(log x)
 *   factorization, and any multiplicative function from its values on prime powers.
 * Usage:
 *   LinearSieve sv(10000000);
 *   sv.primes;  sv.spf[x];  sv.is_prime(x);
 *   sv.factorize(360);                       // {{2, 3}, {3, 2}, {5, 1}}
 *   sv.divisors(12);                         // {1, 2, 3, 4, 6, 12}
 *   auto phi = sv.phi();  auto mu = sv.mu(); // vectors indexed 0..n (index 0 is 0)
 *   // generic: f(p^e), given p, e and pe = p^e; returns f(0..n) with f(1) = 1
 *   auto sigma = sv.multiplicative<long long>(
 *       [](int p, int, int pe) { return ((long long)pe * p - 1) / (p - 1); });
 * Complexity: build O(n), 4 bytes per number; factorize O(log x); multiplicative O(n)
 *   time and 12n bytes of scratch.
 * Notes: For n around 1e9, or only a prime list, use number-theory/segmented-sieve.h.
 */
#pragma once
#include <cassert>

struct LinearSieve {
    int n;
    vector<int> primes;
    vector<int> spf;  // spf[x] = smallest prime factor of x for x >= 2; spf[0] = spf[1] = 0

    LinearSieve(int n_) : n(n_), spf(max(n_, 1) + 1, 0) {
        for (int i = 2; i <= n; i++) {
            if (spf[i] == 0) spf[i] = i, primes.push_back(i);
            // Every composite i * p is visited once, with p = its smallest prime factor.
            for (int p : primes) {
                if (p > spf[i] || (long long)i * p > n) break;
                spf[i * p] = p;
            }
        }
    }

    bool is_prime(int x) const { return x >= 2 && spf[x] == x; }

    vector<pair<int, int>> factorize(int x) const {
        assert(1 <= x && x <= n);
        vector<pair<int, int>> res;
        while (x > 1) {
            int p = spf[x], e = 0;
            while (x % p == 0) x /= p, e++;
            res.push_back({p, e});
        }
        return res;
    }

    vector<int> divisors(int x) const {
        vector<int> res = {1};
        for (auto [p, e] : factorize(x)) {
            int sz = (int)res.size();
            for (int k = 1, pk = p; k <= e; k++, pk *= p) {
                for (int i = 0; i < sz; i++) res.push_back(res[i] * pk);
            }
        }
        sort(res.begin(), res.end());
        return res;
    }

    // f(x) for x in [0, n], from f_pe(p, e, p^e) = f(p^e). f(0) = 0, f(1) = 1.
    template <class T, class F>
    vector<T> multiplicative(F f_pe) const {
        vector<T> f(n + 1, T(0));
        if (n >= 1) f[1] = T(1);
        vector<int> e(n + 1), pe(n + 1);  // exponent of spf[x] in x, and spf[x]^e
        for (int x = 2; x <= n; x++) {
            int p = spf[x], y = x / p;
            if (spf[y] == p) e[x] = e[y] + 1, pe[x] = pe[y] * p;
            else e[x] = 1, pe[x] = p;
            f[x] = pe[x] == x ? T(f_pe(p, e[x], pe[x])) : f[x / pe[x]] * f[pe[x]];
        }
        return f;
    }

    vector<int> phi() const {
        return multiplicative<int>([](int p, int, int pe) { return pe - pe / p; });
    }
    vector<int> mu() const {
        return multiplicative<int>([](int, int e, int) { return e == 1 ? -1 : 0; });
    }
};
