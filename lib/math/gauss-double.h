/**
 * Title: Gaussian Elimination over Reals
 * Description: Linear algebra over doubles with partial pivoting (the largest |entry| in
 *   the column is the pivot): RREF, solving A x = b, rank, determinant and inverse.
 *   An entry with |v| <= eps counts as zero.
 * Usage:
 *   vector<vector<double>> a(n, vector<double>(m));
 *   vector<int> piv = row_reduce_real(a);    // a becomes its RREF; optional (cols, eps) args
 *   vector<double> x;
 *   int r = solve_linear_real(a, b, x);      // -1 if inconsistent, else the rank; x is one
 *                                            // solution (free variables 0), size m
 *   int k = rank_real(a);  double d = determinant_real(a);
 *   auto inv = inverse_real(a);              // optional<vector<vector<double>>>
 * Complexity: O(n m min(n, m)); determinant and inverse O(n^3).
 * Notes: Results are only as good as the conditioning of A. Scale eps with the magnitude of
 *   the input (eps is absolute). For exact answers over a prime field use gauss-mod.
 */
#pragma once

inline vector<int> row_reduce_real(vector<vector<double>>& a, int cols = -1, double eps = 1e-9) {
    int n = (int)a.size(), m = n ? (int)a[0].size() : 0;
    if (cols < 0) cols = m;
    vector<int> piv;
    for (int c = 0, r = 0; c < cols && r < n; c++) {
        int p = r;
        for (int i = r + 1; i < n; i++)
            if (fabs(a[i][c]) > fabs(a[p][c])) p = i;
        if (fabs(a[p][c]) <= eps) continue;
        swap(a[p], a[r]);
        double inv = 1 / a[r][c];
        for (int j = c; j < m; j++) a[r][j] *= inv;
        for (int i = 0; i < n; i++) {
            if (i == r) continue;
            double f = a[i][c];
            if (f == 0) continue;
            for (int j = c; j < m; j++) a[i][j] -= f * a[r][j];
        }
        piv.push_back(c);
        r++;
    }
    return piv;
}

inline int solve_linear_real(const vector<vector<double>>& a, const vector<double>& b,
                             vector<double>& x, double eps = 1e-9) {
    int n = (int)a.size(), m = n ? (int)a[0].size() : 0;
    vector<vector<double>> aug(n);
    for (int i = 0; i < n; i++) {
        aug[i] = a[i];
        aug[i].push_back(b[i]);
    }
    vector<int> piv = row_reduce_real(aug, m, eps);
    int r = (int)piv.size();
    for (int i = r; i < n; i++)
        if (fabs(aug[i][m]) > eps) return -1;
    x.assign(m, 0);
    for (int i = 0; i < r; i++) x[piv[i]] = aug[i][m];
    return r;
}

inline int rank_real(vector<vector<double>> a, double eps = 1e-9) {
    return (int)row_reduce_real(a, -1, eps).size();
}

inline double determinant_real(vector<vector<double>> a) {
    int n = (int)a.size();
    double det = 1;
    for (int c = 0; c < n; c++) {
        int p = c;
        for (int i = c + 1; i < n; i++)
            if (fabs(a[i][c]) > fabs(a[p][c])) p = i;
        if (a[p][c] == 0) return 0;
        if (p != c) swap(a[p], a[c]), det = -det;
        det *= a[c][c];
        for (int i = c + 1; i < n; i++) {
            double f = a[i][c] / a[c][c];
            if (f == 0) continue;
            for (int j = c; j < n; j++) a[i][j] -= f * a[c][j];
        }
    }
    return det;
}

inline optional<vector<vector<double>>> inverse_real(const vector<vector<double>>& a, double eps = 1e-9) {
    int n = (int)a.size();
    vector<vector<double>> aug(n, vector<double>(2 * n, 0));
    for (int i = 0; i < n; i++) {
        copy(a[i].begin(), a[i].end(), aug[i].begin());
        aug[i][n + i] = 1;
    }
    if ((int)row_reduce_real(aug, n, eps).size() < n) return nullopt;
    for (auto& row : aug) row.erase(row.begin(), row.begin() + n);
    return aug;
}
