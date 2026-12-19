/**
 * Title: Lagrange Interpolation
 * Description: The polynomial P of degree < n through n points. interpolate_iota: P(x)
 *   from the values P(0), ..., P(n - 1) in O(n), with prefix and suffix products of (x - j)
 *   and factorial denominators. lagrange_eval / lagrange_coefficients: arbitrary distinct
 *   points, O(n^2). Binomial (Newton) basis: P(x) = sum_k b_k C(x, k), where b holds the
 *   forward differences of the values at 0..n-1.
 * Usage:
 *   mint v = interpolate_iota(ys, x);             // ys[i] = P(i); prime modulus > n
 *   mint w = lagrange_eval(xs, ys, x);            // distinct xs
 *   vector<mint> c = lagrange_coefficients(xs, ys);   // c[k] = [x^k] P
 *   vector<mint> b = values_to_binomial(ys);  ys = binomial_to_values(b);
 * Complexity: interpolate_iota O(n); the others O(n^2).
 * Notes: For many points at once: poly/multipoint-evaluation.h.
 */
#pragma once
#include <cassert>

template <class mint>
mint interpolate_iota(const vector<mint>& ys, mint x) {
    int n = (int)ys.size();
    if (n == 0) return mint(0);
    // P(x) = sum_i ys[i] prod_{j != i} (x - j) / (i - j); the denominator is
    // i! (n - 1 - i)! (-1)^(n - 1 - i).
    vector<mint> suf(n + 1, mint(1)), inv_fact(n, mint(1));
    for (int i = n - 1; i >= 0; i--) suf[i] = suf[i + 1] * (x - mint(i));
    mint fact = 1;
    for (int i = 1; i < n; i++) fact *= mint(i);
    inv_fact[n - 1] = fact.inv();
    for (int i = n - 1; i >= 1; i--) inv_fact[i - 1] = inv_fact[i] * mint(i);
    mint res = 0, pre = 1;
    for (int i = 0; i < n; i++) {
        mint term = ys[i] * pre * suf[i + 1] * inv_fact[i] * inv_fact[n - 1 - i];
        res += (n - 1 - i) % 2 ? -term : term;
        pre *= x - mint(i);
    }
    return res;
}

template <class mint>
mint lagrange_eval(const vector<mint>& xs, const vector<mint>& ys, mint x) {
    assert(xs.size() == ys.size());
    mint res = 0;
    for (size_t i = 0; i < xs.size(); i++) {
        mint num = 1, den = 1;
        for (size_t j = 0; j < xs.size(); j++)
            if (j != i) num *= x - xs[j], den *= xs[i] - xs[j];
        res += ys[i] * num / den;
    }
    return res;
}

template <class mint>
vector<mint> lagrange_coefficients(const vector<mint>& xs, const vector<mint>& ys) {
    assert(xs.size() == ys.size());
    int n = (int)xs.size();
    vector<mint> all(n + 1, mint(0)), res(n, mint(0));  // all = prod_j (x - xs[j])
    all[0] = 1;
    for (int j = 0; j < n; j++)
        for (int k = j + 1; k >= 0; k--) all[k] = (k ? all[k - 1] : mint(0)) - xs[j] * all[k];
    for (int i = 0; i < n; i++) {
        // all / (x - xs[i]) by synthetic division, then scale by ys[i] / prod_{j != i}(xs[i] - xs[j]).
        vector<mint> q(n);
        mint carry = 0;
        for (int k = n; k >= 1; k--) carry = all[k] + carry * xs[i], q[k - 1] = carry;
        mint den = 1;
        for (int j = 0; j < n; j++)
            if (j != i) den *= xs[i] - xs[j];
        mint scale = ys[i] / den;
        for (int k = 0; k < n; k++) res[k] += q[k] * scale;
    }
    return res;
}

template <class mint>
vector<mint> values_to_binomial(vector<mint> ys) {  // b_k = Delta^k P(0)
    int n = (int)ys.size();
    for (int k = 1; k < n; k++)
        for (int i = n - 1; i >= k; i--) ys[i] -= ys[i - 1];
    return ys;
}

template <class mint>
vector<mint> binomial_to_values(vector<mint> b) {  // P(i) = sum_k b_k C(i, k)
    int n = (int)b.size();
    for (int k = n - 1; k >= 1; k--)
        for (int i = k; i < n; i++) b[i] += b[i - 1];
    return b;
}
