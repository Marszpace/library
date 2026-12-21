/**
 * Title: Characteristic Polynomial
 * Description: det(xI - A) over an exact field T (Mint<p>, Fraction, ...). A is first
 *   brought to upper Hessenberg form H by similarity transforms (which keep the
 *   polynomial); then, with p_i the polynomial of H's leading i x i block,
 *   p_{i+1} = (x - h_ii) p_i - sum_{j<i} h_ji (h_{j+1,j} ... h_{i,i-1}) p_j.
 * Usage:
 *   vector<mint> p = characteristic_polynomial(a);   // a is n x n; p[k] = coefficient of
 *                                                     // x^k, size n + 1, p[n] = 1
 * Complexity: O(n^3).
 * Notes: det(A) = (-1)^n p[0]. For det(A + xB) with an invertible B use
 *   det(B) times the characteristic polynomial of -B^-1 A.
 */
#pragma once
#include <cassert>

template <class T>
vector<T> characteristic_polynomial(vector<vector<T>> a) {
    int n = (int)a.size();
    for (int j = 0; j + 2 < n; j++) {
        int p = j + 1;
        while (p < n && a[p][j] == T(0)) p++;
        if (p == n) continue;
        if (p != j + 1) {  // swap rows and columns p, j + 1 (a permutation similarity)
            swap(a[p], a[j + 1]);
            for (auto& row : a) swap(row[p], row[j + 1]);
        }
        T inv = T(1) / a[j + 1][j];
        for (int i = j + 2; i < n; i++) {
            if (a[i][j] == T(0)) continue;
            T f = a[i][j] * inv;
            // row_i -= f row_{j+1}, then col_{j+1} += f col_i (the inverse on the right).
            for (int k = j; k < n; k++) a[i][k] -= f * a[j + 1][k];
            for (int k = 0; k < n; k++) a[k][j + 1] += f * a[k][i];
        }
    }
    vector<vector<T>> p(n + 1);
    p[0] = {T(1)};
    for (int i = 0; i < n; i++) {
        assert((int)a[i].size() == n);
        p[i + 1].assign(i + 2, T(0));
        for (int k = 0; k <= i; k++) {
            p[i + 1][k + 1] += p[i][k];
            p[i + 1][k] -= a[i][i] * p[i][k];
        }
        T prod = 1;
        for (int j = i - 1; j >= 0; j--) {
            prod *= a[j + 1][j];
            if (prod == T(0)) break;  // every further term contains this factor
            T coef = prod * a[j][i];
            if (coef == T(0)) continue;
            for (int k = 0; k <= j; k++) p[i + 1][k] -= coef * p[j][k];
        }
    }
    return p[n];
}
