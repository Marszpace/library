/**
 * Title: Difference Arrays (1D and 2D)
 * Description: Many range additions first, then read the final array once.
 *   Ranges are half-open.
 * Usage:
 *   DifferenceArray<long long> d(n);            // or d(a) to start from an existing array
 *   d.add(l, r, v);                             // a[l..r) += v
 *   vector<long long> a = d.build();
 *   DifferenceArray2D<long long> d2(n, m);
 *   d2.add(x1, y1, x2, y2, v);                  // rows [x1, x2), columns [y1, y2) += v
 *   vector<vector<long long>> g = d2.build();
 * Complexity: add O(1); build O(n) / O(nm).
 * Notes: build() does not reset; more adds after build() are fine (call build() again).
 */
#pragma once
#include <cassert>

template <class T>
struct DifferenceArray {
    vector<T> diff;  // a[i] = diff[0] + ... + diff[i]

    DifferenceArray(int n) : diff(n + 1, T(0)) {}
    DifferenceArray(const vector<T>& a) : diff(a.size() + 1, T(0)) {
        for (size_t i = 0; i < a.size(); i++) add((int)i, (int)i + 1, a[i]);
    }
    void add(int l, int r, T v) {
        assert(0 <= l && l <= r && r < (int)diff.size());
        diff[l] += v;
        diff[r] -= v;
    }
    vector<T> build() const {
        vector<T> a(diff.size() - 1);
        T cur = T(0);
        for (size_t i = 0; i < a.size(); i++) a[i] = cur += diff[i];
        return a;
    }
};

template <class T>
struct DifferenceArray2D {
    int n, m;
    vector<vector<T>> diff;

    DifferenceArray2D(int n_, int m_) : n(n_), m(m_), diff(n_ + 1, vector<T>(m_ + 1, T(0))) {}
    void add(int x1, int y1, int x2, int y2, T v) {
        assert(0 <= x1 && x1 <= x2 && x2 <= n && 0 <= y1 && y1 <= y2 && y2 <= m);
        diff[x1][y1] += v;
        diff[x1][y2] -= v;
        diff[x2][y1] -= v;
        diff[x2][y2] += v;
    }
    vector<vector<T>> build() const {
        vector<vector<T>> g(n, vector<T>(m, T(0)));
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                g[i][j] = diff[i][j];
                if (i > 0) g[i][j] += g[i - 1][j];
                if (j > 0) g[i][j] += g[i][j - 1];
                if (i > 0 && j > 0) g[i][j] -= g[i - 1][j - 1];
            }
        }
        return g;
    }
};
