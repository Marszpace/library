/**
 * Title: Taylor Shift, Shift of Sampling Points
 * Description: taylor_shift: coefficients of P(x + c). With f_i = a_i i!, the result is
 *   b_k = (1/k!) sum_{i >= k} f_i c^(i-k) / (i-k)!, one convolution.
 *   shift_sampling_points: given P(0), ..., P(n - 1) (deg P < n), return P(c), ...,
 *   P(c + m - 1). Lagrange: P(x) = prod_j (x - j) * sum_i w_i / (x - i) with
 *   w_i = P(i) / (i! (n-1-i)! (-1)^(n-1-i)), a convolution against 1 / (c - n + 1 + t).
 *   Points congruent to some i < n mod p are read off directly.
 * Usage:
 *   vector<mint> b = taylor_shift(a, c);                  // NTT prime modulus > n
 *   vector<mint> v = shift_sampling_points(ys, c, m);
 * Complexity: O((n + m) log(n + m)).
 */
#pragma once
#include "poly/fps.h"
#include <cassert>

template <class mint>
vector<mint> taylor_shift(const vector<mint>& a, mint c) {
    int n = (int)a.size();
    if (n == 0) return {};
    vector<mint> fact(n, mint(1)), inv_fact(n);
    for (int i = 1; i < n; i++) fact[i] = fact[i - 1] * mint(i);
    inv_fact[n - 1] = fact[n - 1].inv();
    for (int i = n - 1; i >= 1; i--) inv_fact[i - 1] = inv_fact[i] * mint(i);
    vector<mint> f(n), g(n);
    mint pw = 1;
    for (int i = 0; i < n; i++) f[n - 1 - i] = a[i] * fact[i], g[i] = pw * inv_fact[i], pw *= c;
    vector<mint> h = convolution(f, g), b(n);
    for (int k = 0; k < n; k++) b[k] = h[n - 1 - k] * inv_fact[k];
    return b;
}

template <class mint>
vector<mint> shift_sampling_points(const vector<mint>& ys, mint c, int m) {
    int n = (int)ys.size();
    assert(n >= 1 && m >= 0);
    unsigned long long p = mint::mod();
    vector<mint> fact(n, mint(1)), inv_fact(n);
    for (int i = 1; i < n; i++) fact[i] = fact[i - 1] * mint(i);
    inv_fact[n - 1] = fact[n - 1].inv();
    for (int i = n - 1; i >= 1; i--) inv_fact[i - 1] = inv_fact[i] * mint(i);
    vector<mint> w(n);
    for (int i = 0; i < n; i++) {
        w[i] = ys[i] * inv_fact[i] * inv_fact[n - 1 - i];
        if ((n - 1 - i) % 2) w[i] = -w[i];
    }
    // D_t = c - (n - 1) + t, t in [0, n + m - 1). A zero D_t only meets points read directly.
    int len = n + m - 1;
    vector<mint> D(len), nonzero;
    for (int t = 0; t < len; t++) {
        D[t] = c - mint(n - 1) + mint(t);
        if (D[t] != mint(0)) nonzero.push_back(D[t]);
    }
    vector<mint> inv_nz = batch_inverse(nonzero), h(len, mint(0)), pre(len + 1, mint(1));
    for (int t = 0, z = 0; t < len; t++) {
        if (D[t] != mint(0)) h[t] = inv_nz[z++];
        pre[t + 1] = pre[t] * (D[t] != mint(0) ? D[t] : mint(1));
    }
    vector<mint> pre_inv = batch_inverse(pre);  // all nonzero by construction
    vector<mint> conv = convolution(w, h), res(m);
    for (int k = 0; k < m; k++) {
        unsigned long long x = ((unsigned long long)c.val() + k) % p;
        if (x < (unsigned long long)n) {
            res[k] = ys[x];
            continue;
        }
        mint window = pre[k + n] * pre_inv[k];  // prod_{j<n} (c + k - j), no zero factors
        res[k] = window * conv[k + n - 1];
    }
    return res;
}
