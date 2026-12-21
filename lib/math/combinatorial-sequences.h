/**
 * Title: Combinatorial Sequences
 * Description: Whole rows / prefixes of classic sequences modulo an NTT prime, by power
 *   series (EGF / OGF), plus two that work for any modulus:
 *   - stirling1_row(n): signed s(n, k), k = 0..n (x(x-1)...(x-n+1) = sum s(n, k) x^k),
 *     from the rising factorial built by doubling with a Taylor shift.
 *   - stirling2_row(n): S(n, k), k = 0..n, as one convolution (inclusion-exclusion).
 *   - stirling1_column(n, k), stirling2_column(n, k): s(i, k), S(i, k) for i = 0..n, as
 *     i!/k! [x^(i-k)] g^k with g = -log(1-x)/x (sign (-1)^(i-k)) or (e^x - 1)/x.
 *   - bell_numbers(n): B_0..B_n, EGF exp(e^x - 1).
 *   - bernoulli_numbers(n): B_0..B_n, EGF x/(e^x - 1) (so B_1 = -1/2).
 *   - partition_numbers(n): p(0..n), 1 / prod (1 - x^k) via Euler's pentagonal theorem.
 *   - derangements(n): D_0..D_n (any modulus): D_i = (i-1)(D_{i-1} + D_{i-2}).
 *   - QBinomial: Gaussian binomial [n choose k]_q modulo a prime, q fixed, by q-Lucas.
 * Usage:
 *   vector<mint> s = stirling1_row<mint>(n);            // also stirling2_row
 *   vector<mint> c = stirling2_column<mint>(n, k);      // c[i] = S(i, k); also stirling1_column
 *   bell_numbers<mint>(n);  bernoulli_numbers<mint>(n);  partition_numbers<mint>(n);
 *   derangements<dmint>(n);                              // any modint type
 *   QBinomial<dmint> qb(limit, q);  qb(n, k);            // n, k < limit < prime modulus
 * Complexity: FPS ones O(n log n); derangements O(n); QBinomial build O(limit), query O(1).
 * Notes: All but derangements and QBinomial need an NTT-friendly prime > n (poly/fps.h).
 *   q-Lucas: with d the least j >= 1 where [j]_q = 1 + q + ... + q^(j-1) is 0,
 *   [n choose k]_q = C(n / d, k / d) [n % d choose k % d]_q; q = 1 gives ordinary binomials.
 */
#pragma once
#include "poly/fps.h"
#include "poly/taylor-shift.h"
#include <cassert>

// fact[0..n] and inv_fact[0..n]; the modulus must exceed n.
template <class mint>
pair<vector<mint>, vector<mint>> factorial_tables(int n) {
    vector<mint> fact(n + 1, mint(1)), inv_fact(n + 1);
    for (int i = 1; i <= n; i++) fact[i] = fact[i - 1] * mint(i);
    inv_fact[n] = fact[n].inv();
    for (int i = n; i >= 1; i--) inv_fact[i - 1] = inv_fact[i] * mint(i);
    return {fact, inv_fact};
}

template <class mint>
vector<mint> stirling1_row(int n) {
    // f = x (x + 1) ... (x + len - 1), built by binary doubling: f_{2m}(x) = f_m(x) f_m(x + m).
    vector<mint> f{mint(1)};
    int len = 0;
    for (int bit = 31 - __builtin_clz(max(n, 1)); bit >= 0; bit--) {
        if (len) {
            f = convolution(f, taylor_shift(f, mint(len)));
            len *= 2;
        }
        if (n >> bit & 1) {  // times (x + len)
            vector<mint> g(f.size() + 1, mint(0));
            for (size_t i = 0; i < f.size(); i++) g[i + 1] += f[i], g[i] += f[i] * mint(len);
            f = g, len++;
        }
    }
    f.resize(n + 1);
    for (int k = 0; k <= n; k++)
        if ((n - k) % 2) f[k] = -f[k];  // rising -> falling factorial coefficients
    return f;
}

template <class mint>
vector<mint> stirling2_row(int n) {
    auto [fact, inv_fact] = factorial_tables<mint>(n);
    vector<mint> a(n + 1), b(n + 1);
    for (int i = 0; i <= n; i++) {
        a[i] = mint(i).pow(n) * inv_fact[i];
        b[i] = i % 2 ? -inv_fact[i] : inv_fact[i];
    }
    vector<mint> s = convolution(a, b);
    s.resize(n + 1);
    return s;
}

template <class mint>
vector<mint> stirling_column_impl(int n, int k, bool first_kind) {
    vector<mint> res(n + 1, mint(0));
    if (k > n) return res;
    auto [fact, inv_fact] = factorial_tables<mint>(n + 1);
    int len = n - k + 1;
    vector<mint> g(len);
    for (int j = 0; j < len; j++)  // -log(1-x)/x = sum x^j/(j+1), (e^x-1)/x = sum x^j/(j+1)!
        g[j] = first_kind ? inv_fact[j + 1] * fact[j] : inv_fact[j + 1];
    vector<mint> h = fps_pow(g, (unsigned long long)k, len);
    for (int i = k; i <= n; i++) {
        res[i] = fact[i] * inv_fact[k] * h[i - k];
        if (first_kind && (i - k) % 2) res[i] = -res[i];
    }
    return res;
}

template <class mint>
vector<mint> stirling1_column(int n, int k) {
    return stirling_column_impl<mint>(n, k, true);
}

template <class mint>
vector<mint> stirling2_column(int n, int k) {
    return stirling_column_impl<mint>(n, k, false);
}

template <class mint>
vector<mint> bell_numbers(int n) {
    auto [fact, inv_fact] = factorial_tables<mint>(n);
    vector<mint> g(n + 1, mint(0));
    for (int i = 1; i <= n; i++) g[i] = inv_fact[i];  // e^x - 1
    vector<mint> b = fps_exp(g, n + 1);
    for (int i = 0; i <= n; i++) b[i] *= fact[i];
    return b;
}

template <class mint>
vector<mint> bernoulli_numbers(int n) {
    auto [fact, inv_fact] = factorial_tables<mint>(n + 1);
    vector<mint> g(n + 1);
    for (int i = 0; i <= n; i++) g[i] = inv_fact[i + 1];  // (e^x - 1)/x
    vector<mint> b = fps_inv(g, n + 1);
    for (int i = 0; i <= n; i++) b[i] *= fact[i];
    return b;
}

template <class mint>
vector<mint> partition_numbers(int n) {
    // prod (1 - x^k) = sum_j (-1)^j x^(j(3j-1)/2), over j in Z (pentagonal numbers)
    vector<mint> euler(n + 1, mint(0));
    for (long long j = 0;; j++) {
        long long p1 = j * (3 * j - 1) / 2, p2 = j * (3 * j + 1) / 2;
        if (p1 > n) break;
        mint sign = j % 2 ? mint(-1) : mint(1);
        euler[p1] += sign;
        if (j > 0 && p2 <= n) euler[p2] += sign;
    }
    return fps_inv(euler, n + 1);
}

template <class T>
vector<T> derangements(int n) {
    vector<T> d(n + 1, T(0));
    d[0] = 1;
    for (int i = 2; i <= n; i++) d[i] = T(i - 1) * (d[i - 1] + d[i - 2]);
    return d;
}

template <class T>
struct QBinomial {
    long long d;                          // least j >= 1 with [j]_q == 0 (or limit + 1)
    vector<T> qfact, qinv_fact;           // [i]_q! for i < min(d, limit)
    vector<T> fact, inv_fact;             // i! for i <= (limit - 1) / d

    QBinomial(int limit, T q) {
        assert(limit >= 1);
        d = limit + 1;
        qfact = {T(1)};
        vector<T> qint{T(0)};  // qint[j] = [j]_q
        T cur = 0, qpow = 1;   // [j]_q and q^j
        for (int j = 1; j < limit; j++) {
            cur += qpow, qpow *= q;
            if (cur == T(0)) {
                d = j;
                break;
            }
            qint.push_back(cur);
            qfact.push_back(qfact.back() * cur);
        }
        int m = (int)qfact.size();
        qinv_fact.resize(m);
        qinv_fact[m - 1] = qfact[m - 1].inv();
        for (int i = m - 1; i >= 1; i--) qinv_fact[i - 1] = qinv_fact[i] * qint[i];
        int top = (int)((limit - 1) / d);
        fact.assign(top + 1, T(1));
        for (int i = 1; i <= top; i++) fact[i] = fact[i - 1] * T(i);
        inv_fact.resize(top + 1);
        inv_fact[top] = fact[top].inv();
        for (int i = top; i >= 1; i--) inv_fact[i - 1] = inv_fact[i] * T(i);
    }

    T operator()(long long n, long long k) const {
        if (k < 0 || k > n) return T(0);
        long long n1 = n / d, k1 = k / d, n0 = n % d, k0 = k % d;
        if (k0 > n0) return T(0);
        return fact[n1] * inv_fact[k1] * inv_fact[n1 - k1] * qfact[n0] * qinv_fact[k0] * qinv_fact[n0 - k0];
    }
};
