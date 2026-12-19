/**
 * Title: Sums of Powers and of Exponential Times Polynomial
 * Description: power_sums_table(n, K): S_k = sum_{i<n} i^k for all k <= K, from the EGF
 *   sum_k S_k x^k / k! = (e^(nx) - 1) / (e^x - 1). sum_of_polynomial: sum_{i<n} P(i) from the
 *   values P(0..d) (the prefix sums are a polynomial of degree d + 1). sum_exp_times_poly:
 *   sum_{i<n} r^i P(i). For r != 1 there is F of degree <= d with r F(i+1) - F(i) = P(i), so
 *   the sum is r^n F(n) - F(0); F(i) = r^-i (F(0) + sum_{j<i} r^j P(j)), and F(0) makes the
 *   (d+1)-th finite difference of F vanish. The limit n -> infinity (r != 1) is -F(0).
 *   powers_table(m, d) gives i^d for i <= m with exponentiations at primes only.
 * Usage:
 *   vector<mint> S = power_sums_table<mint>(n, K);   // NTT prime; 0^0 = 1
 *   mint s = sum_of_polynomial(vals, n);             // vals[i] = P(i), i = 0..d
 *   mint t = sum_exp_times_poly(r, vals, n);         // sum_{i<n} r^i P(i)
 *   mint u = sum_exp_times_poly_limit(r, vals);      // sum_{i>=0} r^i P(i), r != 1
 *   auto pw = powers_table<mint>(d + 1, d);           // P(i) = i^d
 * Complexity: power_sums_table O(K log K); the others O(d) (+ O(d log d / log d) for
 *   powers_table); prime modulus > d + 1.
 */
#pragma once
#include "math/lagrange-interpolation.h"
#include "poly/fps.h"
#include <cassert>

template <class mint>
vector<mint> power_sums_table(unsigned long long n, int K) {
    // (e^(nx) - 1)/x over (e^x - 1)/x, both with nonzero constant term.
    vector<mint> num(K + 1), den(K + 1), fact(K + 2, mint(1));
    for (int i = 1; i <= K + 1; i++) fact[i] = fact[i - 1] * mint(i);
    mint nm = mint(n % mint::mod()), pw = nm;
    for (int k = 0; k <= K; k++) {
        mint inv = fact[k + 1].inv();
        num[k] = pw * inv, den[k] = inv;
        pw *= nm;
    }
    vector<mint> q = convolution(num, fps_inv(den, K + 1));
    q.resize(K + 1);
    for (int k = 0; k <= K; k++) q[k] *= fact[k];
    return q;
}

template <class mint>
vector<mint> powers_table(int m, long long d) {  // i^d for i = 0..m (0^0 = 1)
    vector<mint> pw(m + 1, mint(0));
    vector<int> spf(m + 1, 0), primes;
    if (m >= 0) pw[0] = d == 0 ? mint(1) : mint(0);
    if (m >= 1) pw[1] = 1;
    for (int i = 2; i <= m; i++) {
        if (spf[i] == 0) spf[i] = i, primes.push_back(i), pw[i] = mint(i).pow(d);
        for (int p : primes) {
            if (p > spf[i] || (long long)i * p > m) break;
            spf[i * p] = p, pw[i * p] = pw[i] * pw[p];  // completely multiplicative
        }
    }
    return pw;
}

template <class mint>
mint sum_of_polynomial(const vector<mint>& vals, unsigned long long n) {
    vector<mint> pre(vals.size() + 1, mint(0));  // pre[i] = sum_{j<i} P(j), degree d + 1
    for (size_t i = 0; i < vals.size(); i++) pre[i + 1] = pre[i] + vals[i];
    return interpolate_iota(pre, mint(n % mint::mod()));
}

// F(0..d) for r != 0, 1 (see the description), as {F values}.
template <class mint>
vector<mint> exp_poly_antidifference(mint r, const vector<mint>& vals) {
    int d = (int)vals.size() - 1;
    mint r_inv = r.inv();
    // T(i) = sum_{j<i} r^j P(j) and the weights (-1)^(d+1-i) C(d+1, i) r^-i for i = 0..d+1.
    vector<mint> T(d + 2, mint(0)), inv(d + 2, mint(1));
    mint rp = 1;
    for (int i = 0; i <= d; i++) T[i + 1] = T[i] + rp * vals[i], rp *= r;
    unsigned long long p = mint::mod();
    for (int i = 2; i <= d + 1; i++) inv[i] = -inv[p % i] * mint((long long)(p / i));
    mint binom = 1, rip = 1, coef = 0, rhs = 0;  // coef F(0) + rhs = 0
    for (int i = 0; i <= d + 1; i++) {
        mint w = binom * rip;
        if ((d + 1 - i) % 2) w = -w;
        coef += w, rhs += w * T[i];
        if (i <= d) binom *= mint(d + 1 - i) * inv[i + 1];  // C(d+1, i+1)
        rip *= r_inv;
    }
    mint f0 = -rhs / coef;  // coef = (r^-1 - 1)^(d+1) != 0
    vector<mint> F(d + 1);
    rip = 1;
    for (int i = 0; i <= d; i++) F[i] = (f0 + T[i]) * rip, rip *= r_inv;
    return F;
}

template <class mint>
mint sum_exp_times_poly(mint r, const vector<mint>& vals, unsigned long long n) {
    assert(!vals.empty());
    if (r == mint(0)) return n >= 1 ? vals[0] : mint(0);  // only i = 0 (0^0 = 1)
    if (r == mint(1)) return sum_of_polynomial(vals, n);
    vector<mint> F = exp_poly_antidifference(r, vals);
    mint fn = interpolate_iota(F, mint(n % mint::mod()));
    return r.pow((long long)(n % (mint::mod() - 1))) * fn - F[0];
}

template <class mint>
mint sum_exp_times_poly_limit(mint r, const vector<mint>& vals) {
    assert(!vals.empty() && r != mint(1));
    if (r == mint(0)) return vals[0];
    return -exp_poly_antidifference(r, vals)[0];
}
