#include <bits/stdc++.h>
using namespace std;
#include "math/modint.h"
#include "math/gauss-mod.h"
#include "test-utils.h"

template <class T>
using Mat = vector<vector<T>>;

template <class T>
T leibniz_det(const Mat<T>& a) {
    int n = (int)a.size();
    vector<int> perm(n);
    iota(perm.begin(), perm.end(), 0);
    T res = 0;
    do {
        T term = 1;
        for (int i = 0; i < n; i++) term *= a[i][perm[i]];
        int inversions = 0;
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++) inversions += perm[i] > perm[j];
        res += inversions % 2 ? -term : term;
    } while (next_permutation(perm.begin(), perm.end()));
    return res;
}

// Largest k with a nonzero k x k minor.
template <class T>
int brute_rank(const Mat<T>& a) {
    int n = (int)a.size(), m = n ? (int)a[0].size() : 0, best = 0;
    for (int rows = 1; rows < (1 << n); rows++)
        for (int cols = 1; cols < (1 << m); cols++) {
            int k = __builtin_popcount(rows);
            if (k != __builtin_popcount(cols) || k <= best) continue;
            Mat<T> sub;
            for (int i = 0; i < n; i++) {
                if (!(rows >> i & 1)) continue;
                sub.emplace_back();
                for (int j = 0; j < m; j++)
                    if (cols >> j & 1) sub.back().push_back(a[i][j]);
            }
            if (leibniz_det(sub) != T(0)) best = k;
        }
    return best;
}

template <class T>
Mat<T> rand_mat(int n, int m, int max_val, int rank_cap) {
    Mat<T> a(n, vector<T>(m, T(0)));
    if (rank_cap >= min(n, m)) {
        for (auto& row : a)
            for (auto& x : row) x = (int)test::rand_int(0, max_val);
        return a;
    }
    // product of n x k and k x m: rank <= k
    Mat<T> l(n, vector<T>(rank_cap)), r(rank_cap, vector<T>(m));
    for (auto& row : l)
        for (auto& x : row) x = (int)test::rand_int(0, max_val);
    for (auto& row : r)
        for (auto& x : row) x = (int)test::rand_int(0, max_val);
    for (int i = 0; i < n; i++)
        for (int k = 0; k < rank_cap; k++)
            for (int j = 0; j < m; j++) a[i][j] += l[i][k] * r[k][j];
    return a;
}

template <class T>
vector<T> mul(const Mat<T>& a, const vector<T>& x) {
    vector<T> y(a.size(), T(0));
    for (size_t i = 0; i < a.size(); i++)
        for (size_t j = 0; j < x.size(); j++) y[i] += a[i][j] * x[j];
    return y;
}

template <class T>
void run(int max_val) {
    for (int it = 0; it < test::iters(1500); it++) {
        int n = (int)test::rand_int(0, 5), m = (int)test::rand_int(0, 5);
        if (n == 0) m = 0;
        int cap = (int)test::rand_int(0, 5);
        Mat<T> a = rand_mat<T>(n, m, it % 2 ? max_val : 2, cap);
        int r = brute_rank(a);
        CHECK_EQ(matrix_rank(a), r);

        // RREF shape
        Mat<T> e = a;
        vector<int> piv = row_reduce(e);
        CHECK_EQ((int)piv.size(), r);
        for (int i = 0; i < (int)piv.size(); i++) {
            if (i) CHECK(piv[i - 1] < piv[i]);
            for (int k = 0; k < n; k++) CHECK(e[k][piv[i]] == (k == i ? T(1) : T(0)));
            for (int j = 0; j < piv[i]; j++) CHECK(e[i][j] == T(0));
        }
        for (int i = r; i < n; i++)
            for (int j = 0; j < m; j++) CHECK(e[i][j] == T(0));

        // solve: b in the column space half of the time
        vector<T> b(n);
        if (it % 2) {
            vector<T> x0(m);
            for (auto& x : x0) x = (int)test::rand_int(0, max_val);
            b = mul(a, x0);
        } else {
            for (auto& x : b) x = (int)test::rand_int(0, max_val);
        }
        Mat<T> ab = a;
        for (int i = 0; i < n; i++) ab[i].push_back(b[i]);
        bool solvable = brute_rank(ab) == r;
        auto sol = solve_linear(a, b);
        CHECK_EQ(sol.has_value(), solvable);
        if (sol) {
            CHECK((mul(a, sol->x) == b));
            CHECK_EQ((int)sol->kernel.size(), m - r);
            for (auto& v : sol->kernel) CHECK((mul(a, v) == vector<T>(n, T(0))));
            if (!sol->kernel.empty()) CHECK_EQ(matrix_rank(sol->kernel), m - r);
        }

        // square: determinant and inverse
        Mat<T> sq = rand_mat<T>(n, n, it % 2 ? max_val : 2, cap);
        T det = leibniz_det(sq);
        CHECK(determinant(sq) == det);
        auto inv = matrix_inverse(sq);
        CHECK_EQ(inv.has_value(), det != T(0));
        if (inv) {
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++) {
                    T s = 0;
                    for (int k = 0; k < n; k++) s += sq[i][k] * (*inv)[k][j];
                    CHECK(s == (i == j ? T(1) : T(0)));
                }
        }
    }
    // larger: determinant multiplicative, inverse of a product
    for (int it = 0; it < test::iters(20); it++) {
        int n = (int)test::rand_int(1, 40);
        Mat<T> a = rand_mat<T>(n, n, max_val, n), b = rand_mat<T>(n, n, max_val, n), c(n, vector<T>(n, T(0)));
        for (int i = 0; i < n; i++)
            for (int k = 0; k < n; k++)
                for (int j = 0; j < n; j++) c[i][j] += a[i][k] * b[k][j];
        CHECK(determinant(c) == determinant(a) * determinant(b));
        CHECK_EQ(matrix_rank(c) == n, determinant(c) != T(0));
    }
}

int main() {
    run<Mint<998244353>>(998244352);
    run<Mint<5>>(4);
    run<Mint<2>>(1);
    test::pass();
}
