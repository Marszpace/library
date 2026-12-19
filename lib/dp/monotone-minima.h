/**
 * Title: Row Minima of Monotone Matrices (Divide and Conquer, SMAWK)
 * Description: Leftmost minimum column of every row of an n x m matrix given implicitly by
 *   f(i, j). monotone_minima needs the argmins to be non-decreasing down the rows;
 *   smawk needs total monotonicity (every 2 x 2 submatrix keeps the row-minimum order),
 *   which holds for Monge matrices: f(i, j) + f(i', j') <= f(i, j') + f(i', j) for i < i',
 *   j < j'. Typical source: dp[i] = min_j g(j) + w(j, i) with w Monge (concave costs).
 * Usage:
 *   vector<int> arg = monotone_minima(n, m, [&](int i, int j) { return cost(i, j); });
 *   vector<int> arg2 = smawk(n, m, f);       // arg[i] = leftmost argmin of row i
 * Complexity: monotone_minima O((n + m) log n) calls of f; smawk O(n + m).
 */
#pragma once
#include <cassert>

template <class F>
vector<int> monotone_minima(int n, int m, F f) {
    assert(m >= 1 || n == 0);
    vector<int> arg(n);
    // Rows [lo, hi) have their argmins inside columns [clo, chi].
    auto rec = [&](auto&& self, int lo, int hi, int clo, int chi) -> void {
        if (lo >= hi) return;
        int mid = (lo + hi) / 2, best = clo;
        auto best_val = f(mid, clo);
        for (int c = clo + 1; c <= chi; c++) {
            auto v = f(mid, c);
            if (v < best_val) best_val = v, best = c;
        }
        arg[mid] = best;
        self(self, lo, mid, clo, best);
        self(self, mid + 1, hi, best, chi);
    };
    rec(rec, 0, n, 0, m - 1);
    return arg;
}

template <class F>
vector<int> smawk(int n, int m, F f) {
    assert(m >= 1 || n == 0);
    vector<int> arg(n, -1);
    auto rec = [&](auto&& self, const vector<int>& rows, const vector<int>& cols) -> void {
        if (rows.empty()) return;
        // Reduce: drop columns that hold no row minimum, keeping at most |rows| of them.
        // With k = st.size() - 1, column st.back() loses to c on row k, hence on all later rows.
        vector<int> st;
        for (int c : cols) {
            while (!st.empty() && f(rows[st.size() - 1], c) < f(rows[st.size() - 1], st.back()))
                st.pop_back();
            if (st.size() < rows.size()) st.push_back(c);
        }
        vector<int> odd;
        for (size_t i = 1; i < rows.size(); i += 2) odd.push_back(rows[i]);
        self(self, odd, st);
        // Interpolate: an even row's argmin lies between its neighbours' argmins.
        size_t j = 0;
        for (size_t i = 0; i < rows.size(); i += 2) {
            int stop = i + 1 < rows.size() ? arg[rows[i + 1]] : st.back();
            int best = st[j];
            auto best_val = f(rows[i], best);
            while (st[j] != stop) {
                j++;
                auto v = f(rows[i], st[j]);
                if (v < best_val) best_val = v, best = st[j];
            }
            arg[rows[i]] = best;
        }
    };
    vector<int> rows(n), cols(m);
    iota(rows.begin(), rows.end(), 0);
    iota(cols.begin(), cols.end(), 0);
    rec(rec, rows, cols);
    return arg;
}
