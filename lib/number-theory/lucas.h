/**
 * Title: Binomial Coefficients mod a Small Prime (Lucas) and mod Any m (Granville)
 * Description: LucasBinomial(p): C(n, k) mod a prime p as the product of C(n_i, k_i) over
 *   the base-p digits. BinomialMod(m), any m: for each p^e || m, n! = p^v(n) u(n) where
 *   u(n) = the product of the factors coprime to p, computed digit by digit from a table of
 *   such products mod p^e (the product over a full period is +-1 mod p^e). Then
 *   C(n, k) = p^(v(n) - v(k) - v(n-k)) u(n) / (u(k) u(n-k)) mod p^e, joined by CRT.
 * Usage:
 *   LucasBinomial lb(p);          // p prime, tables of size p
 *   long long c = lb(n, k);       // n, k up to 2^64 - 1; 0 if k > n
 *   BinomialMod bm(m);            // any m >= 1, tables of total size <= m
 *   long long d = bm(n, k);
 * Complexity: build O(p) / O(m); query O(log_p n) / O(sum over p | m of log_p n + log m).
 */
#pragma once
#include "number-theory/extended-gcd.h"

struct LucasBinomial {
    long long p;
    vector<long long> fact, inv_fact;

    explicit LucasBinomial(long long p_) : p(p_), fact(p_), inv_fact(p_) {
        fact[0] = 1;
        for (long long i = 1; i < p; i++) fact[i] = fact[i - 1] * i % p;
        inv_fact[p - 1] = mod_inverse(fact[p - 1], p);  // (p - 1)! = -1, invertible
        for (long long i = p - 1; i >= 1; i--) inv_fact[i - 1] = inv_fact[i] * i % p;
    }

    long long operator()(unsigned long long n, unsigned long long k) const {
        if (k > n) return 0;
        long long res = 1 % p;
        for (; n > 0 || k > 0; n /= p, k /= p) {
            long long a = (long long)(n % p), b = (long long)(k % p);
            if (b > a) return 0;
            res = res * fact[a] % p * inv_fact[b] % p * inv_fact[a - b] % p;
        }
        return res;
    }
};

struct BinomialMod {
    struct Part {
        long long p, pe, coef;  // coef: CRT weight, = 1 mod pe and 0 mod m / pe
        int e;
        vector<long long> unit_prod;  // unit_prod[i] = prod of j <= i, p does not divide j, mod pe
    };
    long long m;
    vector<Part> parts;

    explicit BinomialMod(long long m_) : m(m_) {
        long long rest = m;
        for (long long p = 2; p <= rest; p++) {
            if (p * p > rest) p = rest;  // what is left is a prime
            if (rest % p) continue;
            Part q{p, 1, 0, 0, {}};
            while (rest % p == 0) rest /= p, q.pe *= p, q.e++;
            q.unit_prod.assign(q.pe, 1);
            for (long long i = 1; i < q.pe; i++)
                q.unit_prod[i] = q.unit_prod[i - 1] * (i % p ? i : 1) % q.pe;
            long long other = m / q.pe;
            q.coef = (__int128)other * mod_inverse(other % q.pe, q.pe) % m;
            parts.push_back(q);
        }
    }

    long long operator()(unsigned long long n, unsigned long long k) const {
        if (k > n || m == 1) return 0;
        long long res = 0;
        for (const Part& q : parts) res = (long long)((res + (__int128)binom_pe(q, n, k) * q.coef) % m);
        return res;
    }

  private:
    // n! with every factor p removed, mod pe; also adds v_p(n!) to v.
    static long long unit_factorial(const Part& q, unsigned long long n, unsigned long long& v) {
        long long res = 1;
        bool minus_one = q.unit_prod[q.pe - 1] != 1;  // full periods multiply to -1 or 1
        for (; n > 0; n /= q.p) {
            if (minus_one && (n / q.pe) % 2 == 1) res = res * (q.pe - 1) % q.pe;
            res = res * q.unit_prod[n % q.pe] % q.pe;
            v += n / q.p;  // the multiples of p, which recurse as n / p
        }
        return res;
    }

    static long long binom_pe(const Part& q, unsigned long long n, unsigned long long k) {
        unsigned long long vn = 0, vk = 0, vr = 0;  // v_p(n!) <= n - 1 fits
        long long un = unit_factorial(q, n, vn), uk = unit_factorial(q, k, vk);
        long long ur = unit_factorial(q, n - k, vr);
        unsigned long long v = vn - vk - vr;  // >= 0 (Legendre)
        if (v >= (unsigned long long)q.e) return 0;
        long long res = un * mod_inverse(uk * ur % q.pe, q.pe) % q.pe;
        for (unsigned long long i = 0; i < v; i++) res = res * q.p % q.pe;
        return res;
    }
};
