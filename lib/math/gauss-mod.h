/**
 * Title: Gaussian Elimination over a Field
 * Description: Linear algebra over an exact field T (Mint<p> with p prime, Fraction, ...):
 *   reduced row echelon form, solving A x = b with the full solution space, rank,
 *   determinant and inverse. T needs + - * /, == and construction from 0 and 1.
 * Usage:
 *   vector<vector<mint>> a(n, vector<mint>(m));
 *   vector<int> piv = row_reduce(a);         // a becomes its RREF; piv[i] = pivot column of row i
 *   row_reduce(a, k);                        // pivot only in the first k columns (augmented)
 *   int r = matrix_rank(a);  mint d = determinant(a);
 *   auto inv = matrix_inverse(a);            // optional<vector<vector<mint>>>; nullopt if singular
 *   auto sol = solve_linear(a, b);           // optional<LinearSolution<mint>>; nullopt if none
 *   sol->x;                                  // one solution (free variables 0)
 *   sol->kernel;                             // basis of {v : a v = 0}; all solutions x + span
 * Complexity: row_reduce O(r n m) for rank r; determinant O(n^3); inverse O(n^3);
 *   solve O(n m min(n, m) + (m - r) r m).
 * Notes: For doubles use gauss-double, for GF(2) gauss-mod2 (bitsets, 64x faster), and for a
 *   composite modulus det-arbitrary-mod.
 */
#pragma once
#include <cassert>

template <class T>
vector<int> row_reduce(vector<vector<T>>& a, int cols = -1) {
    int n = (int)a.size(), m = n ? (int)a[0].size() : 0;
    if (cols < 0) cols = m;
    vector<int> piv;
    for (int c = 0, r = 0; c < cols && r < n; c++) {
        int p = r;
        while (p < n && a[p][c] == T(0)) p++;
        if (p == n) continue;
        swap(a[p], a[r]);
        T inv = T(1) / a[r][c];
        for (int j = c; j < m; j++) a[r][j] *= inv;
        for (int i = 0; i < n; i++) {
            if (i == r || a[i][c] == T(0)) continue;
            T f = a[i][c];
            for (int j = c; j < m; j++) a[i][j] -= f * a[r][j];
        }
        piv.push_back(c);
        r++;
    }
    return piv;
}

template <class T>
int matrix_rank(vector<vector<T>> a) {
    return (int)row_reduce(a).size();
}

template <class T>
T determinant(vector<vector<T>> a) {
    int n = (int)a.size();
    T det = 1;
    for (int c = 0; c < n; c++) {
        int p = c;
        while (p < n && a[p][c] == T(0)) p++;
        if (p == n) return T(0);
        if (p != c) swap(a[p], a[c]), det = -det;
        det *= a[c][c];
        T inv = T(1) / a[c][c];
        for (int i = c + 1; i < n; i++) {
            if (a[i][c] == T(0)) continue;
            T f = a[i][c] * inv;
            for (int j = c; j < n; j++) a[i][j] -= f * a[c][j];
        }
    }
    return det;
}

template <class T>
optional<vector<vector<T>>> matrix_inverse(const vector<vector<T>>& a) {
    int n = (int)a.size();
    vector<vector<T>> aug(n, vector<T>(2 * n, T(0)));
    for (int i = 0; i < n; i++) {
        assert((int)a[i].size() == n);
        copy(a[i].begin(), a[i].end(), aug[i].begin());
        aug[i][n + i] = 1;
    }
    if ((int)row_reduce(aug, n).size() < n) return nullopt;
    for (auto& row : aug) row.erase(row.begin(), row.begin() + n);
    return aug;
}

template <class T>
struct LinearSolution {
    vector<T> x;               // one solution
    vector<vector<T>> kernel;  // basis of the null space of A
};

template <class T>
optional<LinearSolution<T>> solve_linear(const vector<vector<T>>& a, const vector<T>& b) {
    int n = (int)a.size(), m = n ? (int)a[0].size() : 0;
    assert((int)b.size() == n);
    vector<vector<T>> aug(n);
    for (int i = 0; i < n; i++) {
        aug[i] = a[i];
        aug[i].push_back(b[i]);
    }
    vector<int> piv = row_reduce(aug, m);
    int r = (int)piv.size();
    for (int i = r; i < n; i++)
        if (aug[i][m] != T(0)) return nullopt;  // 0 = nonzero
    LinearSolution<T> sol;
    sol.x.assign(m, T(0));
    for (int i = 0; i < r; i++) sol.x[piv[i]] = aug[i][m];
    vector<char> is_pivot(m, 0);
    for (int c : piv) is_pivot[c] = 1;
    for (int f = 0; f < m; f++) {
        if (is_pivot[f]) continue;
        // x_f = 1, other free variables 0: each pivot variable is -(its row's entry at f).
        vector<T> v(m, T(0));
        v[f] = 1;
        for (int i = 0; i < r; i++) v[piv[i]] = -aug[i][f];
        sol.kernel.push_back(v);
    }
    return sol;
}
