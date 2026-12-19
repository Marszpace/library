/**
 * Title: Formal Power Series: inv, log, exp, pow, sqrt, polynomial division
 * Description: Truncated power series over an NTT prime field, as coefficient vectors.
 *   Newton iterations double the precision: inv g <- g (2 - a g); exp g <- g (1 - log g + a);
 *   sqrt g <- (g + a / g) / 2. log a = integral(a' / a). pow uses exp(k log b) after
 *   splitting off the lowest term c x^i. poly_divmod divides via the reversed inverse.
 * Usage:
 *   using mint = Mint<998244353>;
 *   auto b = fps_inv(a, n);        // a[0] != 0; first n coefficients of 1 / a
 *   auto l = fps_log(a, n);        // a[0] == 1
 *   auto e = fps_exp(a, n);        // a[0] == 0
 *   auto p = fps_pow(a, k, n);     // any a, k up to ~1e18 (0^0 = 1)
 *   auto s = fps_sqrt(a, n);       // optional: nullopt if no square root exists
 *   auto [q, r] = poly_divmod(f, g);   // f = q g + r, deg r < deg g; g nonzero leading
 *   fps_derivative(a);  fps_integral(a);  poly_trim(a);   // trim: drop trailing zeros
 *   vector<mint> inv = batch_inverse(v);   // all v[i] != 0, one modular inversion
 * Complexity: O(n log n) each (exp, sqrt and pow have larger constants: n = 5e5 in ~1 s).
 */
#pragma once
#include "number-theory/mod-sqrt.h"
#include "poly/ntt.h"
#include <cassert>

template <class mint>
void poly_trim(vector<mint>& a) {
    while (!a.empty() && a.back() == mint(0)) a.pop_back();
}

// Inverses of nonzero values with one modular inversion.
template <class mint>
vector<mint> batch_inverse(const vector<mint>& v) {
    int n = (int)v.size();
    vector<mint> pre(n + 1, mint(1)), res(n);
    for (int i = 0; i < n; i++) pre[i + 1] = pre[i] * v[i];
    mint inv = pre[n].inv();
    for (int i = n - 1; i >= 0; i--) res[i] = inv * pre[i], inv *= v[i];
    return res;
}

template <class mint>
vector<mint> fps_inv(const vector<mint>& a, int n) {
    assert(!a.empty() && a[0] != mint(0) && n >= 0);
    vector<mint> g{a[0].inv()};
    for (int m = 1; m < n; m *= 2) {  // g is correct mod x^m; now mod x^(2m)
        vector<mint> t(a.begin(), a.begin() + min((int)a.size(), 2 * m));
        t = convolution(t, g);
        t.resize(2 * m);
        for (auto& x : t) x = -x;
        t[0] += 2;
        g = convolution(g, t);
        g.resize(2 * m);
    }
    g.resize(n);
    return g;
}

template <class mint>
vector<mint> fps_derivative(const vector<mint>& a) {
    vector<mint> d(max(0, (int)a.size() - 1));
    for (size_t i = 1; i < a.size(); i++) d[i - 1] = a[i] * mint((long long)i);
    return d;
}

template <class mint>
vector<mint> fps_integral(const vector<mint>& a) {
    int n = (int)a.size();
    vector<mint> inv(n + 1, mint(1)), res(n + 1, mint(0));
    unsigned long long p = mint::mod();
    for (int i = 2; i <= n; i++) inv[i] = -inv[p % i] * mint((long long)(p / i));  // p prime > n
    for (int i = 0; i < n; i++) res[i + 1] = a[i] * inv[i + 1];
    return res;
}

template <class mint>
vector<mint> fps_log(const vector<mint>& a, int n) {
    assert(!a.empty() && a[0] == mint(1));
    if (n == 0) return {};
    vector<mint> d = fps_derivative(vector<mint>(a.begin(), a.begin() + min((int)a.size(), n)));
    vector<mint> q = convolution(d, fps_inv(a, n));
    q.resize(n - 1);
    q = fps_integral(q);
    q.resize(n);
    return q;
}

template <class mint>
vector<mint> fps_exp(const vector<mint>& a, int n) {
    assert(a.empty() || a[0] == mint(0));
    vector<mint> g{mint(1)};
    for (int m = 1; m < n; m *= 2) {
        vector<mint> t = fps_log(g, 2 * m);  // g (1 - log g + a) mod x^(2m)
        for (int i = 0; i < 2 * m; i++) t[i] = (i < (int)a.size() ? a[i] : mint(0)) - t[i];
        t[0] += 1;
        g = convolution(g, t);
        g.resize(2 * m);
    }
    g.resize(n);
    return g;
}

template <class mint>
vector<mint> fps_pow(const vector<mint>& a, unsigned long long k, int n) {
    vector<mint> res(n, mint(0));
    if (n == 0) return res;
    if (k == 0) {
        res[0] = 1;
        return res;
    }
    int i = 0;
    while (i < (int)a.size() && a[i] == mint(0)) i++;
    if (i == (int)a.size() || (unsigned __int128)i * k >= (unsigned __int128)n) return res;
    int shift = (int)(i * k), len = n - shift;
    mint c = a[i], c_inv = c.inv();
    vector<mint> b(a.begin() + i, a.begin() + min((int)a.size(), i + len));
    for (auto& x : b) x *= c_inv;  // b = a / (c x^i), b[0] = 1
    vector<mint> l = fps_log(b, len);
    mint km = mint(k % mint::mod());
    for (auto& x : l) x *= km;
    vector<mint> e = fps_exp(l, len);
    mint ck = c.pow((long long)(k % (mint::mod() - 1)));  // c^k by Fermat
    for (int j = 0; j < len; j++) res[shift + j] = e[j] * ck;
    return res;
}

template <class mint>
optional<vector<mint>> fps_sqrt(const vector<mint>& a, int n) {
    vector<mint> res(n, mint(0));
    int i = 0;
    while (i < (int)a.size() && a[i] == mint(0)) i++;
    if (i == (int)a.size() || i / 2 >= n) return res;  // zero (to this precision)
    if (i % 2) return nullopt;
    long long s = mod_sqrt(a[i].val(), mint::mod());
    if (s < 0) return nullopt;
    int len = n - i / 2;
    mint c_inv = a[i].inv(), inv2 = mint(2).inv();
    vector<mint> b(a.begin() + i, a.begin() + min((int)a.size(), i + len));
    for (auto& x : b) x *= c_inv;  // b[0] = 1, sqrt(b)[0] = 1
    vector<mint> g{mint(1)};
    for (int m = 1; m < len; m *= 2) {
        vector<mint> t(b.begin(), b.begin() + min((int)b.size(), 2 * m));
        t = convolution(t, fps_inv(g, 2 * m));
        t.resize(2 * m);
        g.resize(2 * m);
        for (int j = 0; j < 2 * m; j++) g[j] = (g[j] + t[j]) * inv2;
    }
    for (int j = 0; j < len; j++) res[i / 2 + j] = g[j] * mint(s);
    return res;
}

template <class mint>
pair<vector<mint>, vector<mint>> poly_divmod(vector<mint> f, vector<mint> g) {
    poly_trim(f), poly_trim(g);
    assert(!g.empty());
    int n = (int)f.size(), m = (int)g.size();
    if (n < m) return {{}, f};
    // rev(q) = rev(f) / rev(g) mod x^(n - m + 1)
    int len = n - m + 1;
    vector<mint> rf(f.rbegin(), f.rend()), rg(g.rbegin(), g.rend());
    rf.resize(len);
    vector<mint> q = convolution(rf, fps_inv(rg, len));
    q.resize(len);
    reverse(q.begin(), q.end());
    vector<mint> qg = convolution(q, g), r(m - 1);
    for (int i = 0; i < m - 1; i++) r[i] = f[i] - qg[i];
    poly_trim(q), poly_trim(r);
    return {q, r};
}
