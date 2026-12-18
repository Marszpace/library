/**
 * Title: Hungarian Algorithm (Assignment Problem)
 * Description: Minimum-cost assignment of every row of an n x m cost matrix (n <= m) to a
 *   distinct column. Rows are added one by one; each addition is a Dijkstra-like search
 *   over columns with dual potentials u (rows) and v (columns), kept so that
 *   a[i][j] - u[i] - v[j] >= 0, with equality on matched pairs.
 * Usage:
 *   vector<vector<long long>> a(n, vector<long long>(m));    // n <= m
 *   auto [cost, col] = hungarian(a);           // row i -> column col[i]
 *   // maximum weight: negate the costs; floating point costs work as well
 * Complexity: O(n^2 m).
 */
#pragma once
#include <cassert>

template <class T>
pair<T, vector<int>> hungarian(const vector<vector<T>>& a) {
    int n = (int)a.size();
    if (n == 0) return {T(0), {}};
    int m = (int)a[0].size();
    assert(n <= m);
    const T INF = numeric_limits<T>::max();
    // 1-based rows and columns; column 0 is a virtual column holding the row being added
    vector<T> u(n + 1, T(0)), v(m + 1, T(0));
    vector<int> row_of(m + 1, 0), prev_col(m + 1, 0);
    for (int i = 1; i <= n; i++) {
        row_of[0] = i;
        int j0 = 0;  // current column of the search tree
        vector<T> slack(m + 1, INF);
        vector<char> used(m + 1, false);
        do {
            used[j0] = true;
            int i0 = row_of[j0], j1 = 0;
            T delta = INF;
            for (int j = 1; j <= m; j++) {
                if (used[j]) continue;
                T reduced = a[i0 - 1][j - 1] - u[i0] - v[j];
                if (reduced < slack[j]) slack[j] = reduced, prev_col[j] = j0;
                if (slack[j] < delta) delta = slack[j], j1 = j;
            }
            for (int j = 0; j <= m; j++) {  // shift duals so column j1 becomes tight
                if (used[j]) u[row_of[j]] += delta, v[j] -= delta;
                else slack[j] -= delta;
            }
            j0 = j1;
        } while (row_of[j0] != 0);  // reached a free column
        for (int j = j0; j != 0;) {  // flip the alternating path back to the virtual column
            int pj = prev_col[j];
            row_of[j] = row_of[pj], j = pj;
        }
    }
    vector<int> col(n);
    T cost = T(0);
    for (int j = 1; j <= m; j++)
        if (row_of[j]) col[row_of[j] - 1] = j - 1;
    for (int i = 0; i < n; i++) cost += a[i][col[i]];
    return {cost, col};
}
