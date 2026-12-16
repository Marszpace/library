/**
 * Title: Matrix (generic scalar)
 * Description: Dense matrix over any scalar type with + - * (long long, double, Mint, ...):
 *   products, powers (linear recurrences, counting walks), matrix-vector products.
 * Usage:
 *   Matrix<mint> a(n, m);                   // zeros; or Matrix<mint> a(vector<vector<mint>>)
 *   a[i][j] = 5;
 *   Matrix<mint> c = a * b;                 // (n x m) * (m x k)
 *   Matrix<mint> p = a.pow(k);              // square only; pow(0) = identity
 *   vector<mint> y = a * x;                 // matrix-vector
 *   Matrix<mint>::identity(n);  a + b;  a - b;  a.transpose();
 * Complexity: product O(nmk), pow O(n^3 log k), sum O(nm).
 * Notes: For Fibonacci-style recurrences, put the recurrence in a companion matrix and use
 *   pow. Integer products are not reduced: use a modint for anything that can overflow.
 */
#pragma once
#include <cassert>

template <class T>
struct Matrix {
    int n, m;
    vector<vector<T>> a;

    Matrix(int n_ = 0, int m_ = 0) : n(n_), m(m_), a(n_, vector<T>(m_, T(0))) {}
    Matrix(const vector<vector<T>>& v) : n((int)v.size()), m(v.empty() ? 0 : (int)v[0].size()), a(v) {}

    static Matrix identity(int n) {
        Matrix r(n, n);
        for (int i = 0; i < n; i++) r.a[i][i] = T(1);
        return r;
    }

    vector<T>& operator[](int i) { return a[i]; }
    const vector<T>& operator[](int i) const { return a[i]; }

    Matrix operator*(const Matrix& o) const {
        assert(m == o.n);
        Matrix r(n, o.m);
        // i-k-j order: the inner loop runs over contiguous rows (cache friendly).
        for (int i = 0; i < n; i++) {
            for (int k = 0; k < m; k++) {
                const T x = a[i][k];
                for (int j = 0; j < o.m; j++) r.a[i][j] += x * o.a[k][j];
            }
        }
        return r;
    }
    vector<T> operator*(const vector<T>& v) const {
        assert(m == (int)v.size());
        vector<T> r(n, T(0));
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) r[i] += a[i][j] * v[j];
        return r;
    }
    Matrix operator+(const Matrix& o) const {
        assert(n == o.n && m == o.m);
        Matrix r = *this;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) r.a[i][j] += o.a[i][j];
        return r;
    }
    Matrix operator-(const Matrix& o) const {
        assert(n == o.n && m == o.m);
        Matrix r = *this;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) r.a[i][j] -= o.a[i][j];
        return r;
    }
    Matrix& operator*=(const Matrix& o) { return *this = *this * o; }

    Matrix transpose() const {
        Matrix r(m, n);
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) r.a[j][i] = a[i][j];
        return r;
    }

    Matrix pow(long long k) const {
        assert(n == m && k >= 0);
        Matrix res = identity(n), base = *this;
        for (; k > 0; k >>= 1) {
            if (k & 1) res *= base;
            base *= base;
        }
        return res;
    }
};
