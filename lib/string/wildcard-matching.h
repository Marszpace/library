/**
 * Title: Pattern Matching with Wildcards (FFT)
 * Description: For every shift i, whether t matches s[i, i + |t|) when the wildcard
 *   character matches anything (in s and in t). With random nonzero values for letters and
 *   0 for wildcards, position i matches iff sum_j t_j s_{i+j} (t_j - s_{i+j})^2 = 0; the
 *   three resulting sums are convolutions modulo 998244353.
 * Usage:
 *   vector<char> ok = wildcard_matching(s, t, '*');   // size |s| - |t| + 1 (empty if |t| > |s|)
 * Complexity: O((n + m) log(n + m)), 3 convolutions.
 * Notes: Monte Carlo: a false match at a given shift has probability <= 4 / 998244353.
 */
#pragma once
#include "math/modint.h"
#include "poly/ntt.h"

inline vector<char> wildcard_matching(const string& s, const string& t, char wild = '*') {
    using mint = Mint<998244353>;
    int n = (int)s.size(), m = (int)t.size();
    if (m > n) return {};
    static mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
    array<mint, 256> val;
    for (auto& v : val) v = mint(rng() % 998244352 + 1);
    auto code = [&](char ch) { return ch == wild ? mint(0) : val[(unsigned char)ch]; };
    vector<mint> a1(n), a2(n), a3(n), b1(m), b2(m), b3(m);
    for (int i = 0; i < n; i++) a1[i] = code(s[i]), a2[i] = a1[i] * a1[i], a3[i] = a2[i] * a1[i];
    for (int j = 0; j < m; j++) {  // t reversed
        b1[j] = code(t[m - 1 - j]), b2[j] = b1[j] * b1[j], b3[j] = b2[j] * b1[j];
    }
    // sum t s (t - s)^2 = t^3 s - 2 t^2 s^2 + t s^3
    auto x = convolution(a1, b3), y = convolution(a2, b2), z = convolution(a3, b1);
    vector<char> ok(n - m + 1);
    for (int i = 0; i <= n - m; i++) ok[i] = (x[i + m - 1] - mint(2) * y[i + m - 1] + z[i + m - 1]).val() == 0;
    return ok;
}
