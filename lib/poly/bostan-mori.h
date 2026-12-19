/**
 * Title: Bostan-Mori: Coefficients of Rational Series, Linear Recurrences
 * Description: P(x)/Q(x) = P(x)Q(-x) / V(x^2) with V(x^2) = Q(x)Q(-x), so [x^k] needs only
 *   the even or odd half of P(x)Q(-x) and halves k: bostan_mori is O(M(d) log k).
 *   inverse_coefficients_range returns len consecutive coefficients of 1 / Q starting at
 *   x^k with the same halving; the window shrinks to about deg Q per level.
 *   For a_n = sum_{j=1}^{d} c_j a_{n-j}: A(x) = P / Q with Q = 1 - sum c_j x^j and
 *   P = (A Q) mod x^d.
 * Usage:
 *   mint v = bostan_mori(P, Q, k);                     // [x^k] P/Q, Q[0] != 0
 *   vector<mint> w = inverse_coefficients_range(Q, k, len);   // [x^k .. x^(k+len)) of 1/Q
 *   mint t = linear_recurrence_kth(a, c, k);           // a[0..d-1], c[0] = c_1, ..., c[d-1] = c_d
 *   vector<mint> ts = linear_recurrence_terms(a, c, k, m);    // a_k, ..., a_(k+m-1)
 * Complexity: O(d log d log k) for one term; terms add O((m + d) log(m + d)).
 */
#pragma once
#include "poly/fps.h"
#include <cassert>

template <class mint>
mint bostan_mori(vector<mint> P, vector<mint> Q, unsigned long long k) {
    assert(!Q.empty() && Q[0] != mint(0));
    while (k > 0 && !P.empty()) {
        vector<mint> Qm = Q;
        for (size_t i = 1; i < Qm.size(); i += 2) Qm[i] = -Qm[i];  // Q(-x)
        vector<mint> U = convolution(P, Qm), V = convolution(Q, Qm);
        P.clear(), Q.clear();
        for (size_t i = k & 1; i < U.size(); i += 2) P.push_back(U[i]);
        for (size_t i = 0; i < V.size(); i += 2) Q.push_back(V[i]);
        k >>= 1;
    }
    return P.empty() ? mint(0) : P[0] / Q[0];
}

template <class mint>
vector<mint> inverse_coefficients_range(vector<mint> Q, unsigned long long k, int len) {
    assert(!Q.empty() && Q[0] != mint(0) && len >= 0);
    int d = (int)Q.size() - 1;
    if (len == 0) return {};
    if (k <= 2 * (unsigned long long)(d + len) + 64) {  // small offset: expand directly
        vector<mint> inv = fps_inv(Q, (int)k + len);
        return vector<mint>(inv.begin() + k, inv.end());
    }
    // [x^n] 1/Q = sum_j Q(-x)_j [x^(n-j)] 1/V(x^2), and only even n - j contribute.
    vector<mint> Qm = Q;
    for (int i = 1; i <= d; i += 2) Qm[i] = -Qm[i];
    vector<mint> V = convolution(Q, Qm), W;
    for (int i = 0; i <= 2 * d; i += 2) W.push_back(V[i]);
    unsigned long long lo = k - d;  // smallest n - j needed (k > d here)
    unsigned long long s0 = (lo + 1) / 2, s1 = (k + len - 1) / 2;  // even m = 2s in range
    vector<mint> R = inverse_coefficients_range(W, s0, (int)(s1 - s0 + 1));
    vector<mint> E(d + len, mint(0));  // E[t] = [x^(lo + t)] 1/V(x^2)
    for (unsigned long long s = s0; s <= s1; s++) E[2 * s - lo] = R[s - s0];
    vector<mint> conv = convolution(Qm, E);
    return vector<mint>(conv.begin() + d, conv.begin() + d + len);
}

template <class mint>
pair<vector<mint>, vector<mint>> linear_recurrence_fraction(const vector<mint>& a, const vector<mint>& c) {
    int d = (int)c.size();
    assert(d >= 1 && (int)a.size() >= d);
    vector<mint> Q(d + 1);
    Q[0] = 1;
    for (int j = 1; j <= d; j++) Q[j] = -c[j - 1];
    vector<mint> P = convolution(vector<mint>(a.begin(), a.begin() + d), Q);
    P.resize(d);
    return {P, Q};
}

template <class mint>
mint linear_recurrence_kth(const vector<mint>& a, const vector<mint>& c, unsigned long long k) {
    auto [P, Q] = linear_recurrence_fraction(a, c);
    return bostan_mori(P, Q, k);
}

template <class mint>
vector<mint> linear_recurrence_terms(const vector<mint>& a, const vector<mint>& c, unsigned long long k, int m) {
    auto [P, Q] = linear_recurrence_fraction(a, c);
    int d = (int)c.size();
    // a_(k+t) = sum_{j<d} P_j u_(k+t-j) with u = 1/Q: fetch u on [lo, k + m - 1].
    unsigned long long lo = k >= (unsigned long long)(d - 1) ? k - (d - 1) : 0;
    vector<mint> u = inverse_coefficients_range(Q, lo, (int)(k + m - lo));
    vector<mint> conv = convolution(P, u), res(m);
    for (int t = 0; t < m; t++) res[t] = conv[k + t - lo];
    return res;
}
