/**
 * Title: Dirichlet Convolution, Moebius Inversion, Prefix-Sum Products
 * Description: Arithmetic functions as vectors f[0..n] (f[0] unused, kept 0).
 *   dirichlet_convolution / dirichlet_inverse: (f * g)(m) = sum_{d | m} f(d) g(m / d).
 *   divisor_zeta: f(m) <- sum_{d | m} f(d) (multiply by 1); divisor_mobius undoes it (mu).
 *   multiple_zeta: f(d) <- sum_{d | m <= n} f(m); multiple_mobius undoes it.
 *   On quotient tables of prefix sums F(v) = sum_{i <= v} f(i), v in Q_n:
 *   dirichlet_convolution_prefix gives H for h = f * g by the hyperbola method
 *   H(x) = sum_{i <= s} (f(i) G(x / i) + g(i) F(x / i)) - F(s) G(s), s = floor(sqrt x);
 *   dirichlet_inverse_prefix solves the same identity for f * u = e, where the i = 1 term
 *   f(1) U(x) is the only unknown at x.
 * Usage:
 *   vector<T> h = dirichlet_convolution(f, g);   // sizes n + 1 (equal)
 *   vector<T> u = dirichlet_inverse(f);          // f[1] invertible in T
 *   divisor_zeta(f);  divisor_mobius(f);  multiple_zeta(f);  multiple_mobius(f);
 *   QuotientTable<T> H = dirichlet_convolution_prefix(F, G);   // same n
 *   QuotientTable<T> U = dirichlet_inverse_prefix(F);
 * Complexity: convolution, inverse O(n log n); zeta / mobius O(n log log n). Prefix
 *   versions O(n^(3/4)) time (n = 1e12 in ~10 s: fine for n <= ~1e11), O(sqrt n) memory.
 */
#pragma once
#include "number-theory/quotient-table.h"
#include <cassert>

template <class T>
vector<T> dirichlet_convolution(const vector<T>& f, const vector<T>& g) {
    assert(f.size() == g.size());
    int n = (int)f.size() - 1;
    vector<T> h(n + 1, T(0));
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n / i; j++) h[i * j] += f[i] * g[j];
    return h;
}

template <class T>
vector<T> dirichlet_inverse(const vector<T>& f) {
    int n = (int)f.size() - 1;
    assert(n >= 1);
    vector<T> g(n + 1, T(0));
    T inv1 = T(1) / f[1];
    g[1] = inv1;
    // (f * g)(m) = 0 for m >= 2: subtract f(d) g(m / d) for d >= 2, divide by f(1).
    vector<T> acc(n + 1, T(0));
    for (int j = 1; j <= n; j++) {
        if (j >= 2) g[j] = (T(0) - acc[j]) * inv1;  // all d >= 2 terms for j are in
        for (int d = 2; d <= n / j; d++) acc[d * j] += f[d] * g[j];
    }
    return g;
}

// Primes up to n (helper for the zeta / mobius transforms).
inline vector<int> dirichlet_primes(int n) {
    vector<int> ps;
    vector<bool> comp(n + 1);
    for (int p = 2; p <= n; p++) {
        if (comp[p]) continue;
        ps.push_back(p);
        for (long long q = (long long)p * p; q <= n; q += p) comp[q] = true;
    }
    return ps;
}

// Each is a product of per-prime "prefix sums along powers of p", so one pass per prime.
template <class T>
void divisor_zeta(vector<T>& f) {
    int n = (int)f.size() - 1;
    for (int p : dirichlet_primes(n))
        for (int i = 1; i <= n / p; i++) f[i * p] += f[i];
}

template <class T>
void divisor_mobius(vector<T>& f) {
    int n = (int)f.size() - 1;
    for (int p : dirichlet_primes(n))
        for (int i = n / p; i >= 1; i--) f[i * p] -= f[i];
}

template <class T>
void multiple_zeta(vector<T>& f) {
    int n = (int)f.size() - 1;
    for (int p : dirichlet_primes(n))
        for (int i = n / p; i >= 1; i--) f[i] += f[i * p];
}

template <class T>
void multiple_mobius(vector<T>& f) {
    int n = (int)f.size() - 1;
    for (int p : dirichlet_primes(n))
        for (int i = 1; i <= n / p; i++) f[i] -= f[i * p];
}

template <class T>
QuotientTable<T> dirichlet_convolution_prefix(const QuotientTable<T>& F, const QuotientTable<T>& G) {
    assert(F.n == G.n);
    long long n = F.n, sq = F.sq, hi_n = (long long)F.hi.size() - 1;
    vector<T> f(sq + 1, T(0)), g(sq + 1, T(0));  // pointwise values below sqrt n
    for (long long i = 1; i <= sq; i++) f[i] = F.lo[i] - F.lo[i - 1], g[i] = G.lo[i] - G.lo[i - 1];
    QuotientTable<T> H(n);
    auto isqrt = [](long long x) {
        long long s = (long long)sqrtl((long double)x);
        while (s * s > x) s--;
        while ((s + 1) * (s + 1) <= x) s++;
        return s;
    };
    for (long long x = 1; x <= sq; x++) {  // small x: all quotients x / i are small too
        long long s = isqrt(x);
        T acc = T(0) - F.lo[s] * G.lo[s];
        for (long long i = 1; i <= s; i++) acc += f[i] * G.lo[x / i] + g[i] * F.lo[x / i];
        H.lo[x] = acc;
    }
    for (long long c = 1; c <= hi_n; c++) {  // x = n / c: x / i = n / (c i), often a hi slot
        long long x = n / c, s = isqrt(x);
        T acc = T(0) - F.lo[s] * G.lo[s];
        for (long long i = 1; i <= s; i++) {
            long long d = c * i;
            if (d <= hi_n) acc += f[i] * G.hi[d] + g[i] * F.hi[d];
            else {
                long long q = x / i;
                acc += f[i] * G.lo[q] + g[i] * F.lo[q];
            }
        }
        H.hi[c] = acc;
    }
    return H;
}

template <class T>
QuotientTable<T> dirichlet_inverse_prefix(const QuotientTable<T>& F) {
    long long n = F.n, sq = F.sq, hi_n = (long long)F.hi.size() - 1;
    vector<T> f(sq + 1, T(0));
    for (long long i = 1; i <= sq; i++) f[i] = F.lo[i] - F.lo[i - 1];
    vector<T> u = dirichlet_inverse(f);  // pointwise below sqrt n
    QuotientTable<T> U(n);
    for (long long i = 1; i <= sq; i++) U.lo[i] = U.lo[i - 1] + u[i];
    // Hyperbola on f * u = e at x: the i = 1 term f(1) U(x) is the only unknown; every
    // other U(x / i) is a smaller quotient. Large x = n / c in ascending order (c down).
    T inv1 = T(1) / f[1];
    for (long long c = hi_n; c >= 1; c--) {
        long long x = n / c, s = (long long)sqrtl((long double)x);
        while (s * s > x) s--;
        while ((s + 1) * (s + 1) <= x) s++;
        T acc = T(0) - F.lo[s] * U.lo[s];
        for (long long i = 1; i <= s; i++) {
            long long d = c * i;
            if (d <= hi_n) acc += (i > 1 ? f[i] * U.hi[d] : T(0)) + u[i] * F.hi[d];
            else {
                long long q = x / i;
                acc += (i > 1 ? f[i] * U.lo[q] : T(0)) + u[i] * F.lo[q];
            }
        }
        U.hi[c] = (T(1) - acc) * inv1;
    }
    return U;
}
