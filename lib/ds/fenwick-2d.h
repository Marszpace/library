/**
 * Title: 2D Fenwick Tree (dense)
 * Description: Fenwick2D: point add, rectangle sum on an n x m grid.
 *   RangeFenwick2D: rectangle add, rectangle sum (four 2D trees, same idea as RangeFenwick).
 *   Rectangles are half-open: rows [x1, x2), columns [y1, y2).
 * Usage:
 *   Fenwick2D<long long> f(n, m);
 *   f.add(x, y, v);  f.prefix(x, y);  f.sum(x1, y1, x2, y2);
 *   RangeFenwick2D<long long> g(n, m);
 *   g.add(x1, y1, x2, y2, v);  g.sum(x1, y1, x2, y2);
 * Complexity: O(log n log m) per operation; memory O(nm) (x4 for RangeFenwick2D).
 * Notes: For sparse or huge coordinates use fenwick-2d-offline.h.
 */
#pragma once
#include <cassert>

template <class T>
struct Fenwick2D {
    int n, m;
    vector<vector<T>> t;

    Fenwick2D(int n_ = 0, int m_ = 0) : n(n_), m(m_), t(n_ + 1, vector<T>(m_ + 1, T(0))) {}

    void add(int x, int y, T v) {
        assert(0 <= x && x < n && 0 <= y && y < m);
        for (int i = x + 1; i <= n; i += i & -i)
            for (int j = y + 1; j <= m; j += j & -j) t[i][j] += v;
    }
    // Sum over rows [0, x), columns [0, y).
    T prefix(int x, int y) const {
        assert(0 <= x && x <= n && 0 <= y && y <= m);
        T s = T(0);
        for (int i = x; i > 0; i -= i & -i)
            for (int j = y; j > 0; j -= j & -j) s += t[i][j];
        return s;
    }
    T sum(int x1, int y1, int x2, int y2) const {
        return prefix(x2, y2) - prefix(x1, y2) - prefix(x2, y1) + prefix(x1, y1);
    }
};

template <class T>
struct RangeFenwick2D {
    int n, m;
    // Corner (i, j) of the 2D difference array d contributes d * (x - i) * (y - j) to
    // prefix(x, y) when i < x and j < y; expanding gives four trees.
    Fenwick2D<T> a, bx, by, bxy;

    RangeFenwick2D(int n_ = 0, int m_ = 0)
        : n(n_), m(m_), a(n_ + 1, m_ + 1), bx(n_ + 1, m_ + 1), by(n_ + 1, m_ + 1), bxy(n_ + 1, m_ + 1) {}

    void add(int x1, int y1, int x2, int y2, T v) {
        assert(0 <= x1 && x1 <= x2 && x2 <= n && 0 <= y1 && y1 <= y2 && y2 <= m);
        corner(x1, y1, v), corner(x1, y2, -v), corner(x2, y1, -v), corner(x2, y2, v);
    }
    T prefix(int x, int y) const {
        return a.prefix(x, y) * T(x) * T(y) - bx.prefix(x, y) * T(y) - by.prefix(x, y) * T(x) +
               bxy.prefix(x, y);
    }
    T sum(int x1, int y1, int x2, int y2) const {
        return prefix(x2, y2) - prefix(x1, y2) - prefix(x2, y1) + prefix(x1, y1);
    }

private:
    void corner(int i, int j, T v) {
        a.add(i, j, v);
        bx.add(i, j, v * T(i));
        by.add(i, j, v * T(j));
        bxy.add(i, j, v * T(i) * T(j));
    }
};
