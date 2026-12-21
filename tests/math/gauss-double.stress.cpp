#include <bits/stdc++.h>
using namespace std;
#include "math/modint.h"
#include "math/gauss-mod.h"
#include "math/gauss-double.h"
#include "test-utils.h"

using Mat = vector<vector<double>>;
using mint = Mint<998244353>;

// Small integer matrices: every minor is below the prime, so the exact rank over Q equals
// the rank mod p.
int exact_rank(const Mat& a) {
    vector<vector<mint>> b(a.size());
    for (size_t i = 0; i < a.size(); i++)
        for (double x : a[i]) b[i].push_back(mint((long long)llround(x)));
    return matrix_rank(b);
}

double leibniz_det(const Mat& a) {
    int n = (int)a.size();
    vector<int> perm(n);
    iota(perm.begin(), perm.end(), 0);
    double res = 0;
    do {
        double term = 1;
        for (int i = 0; i < n; i++) term *= a[i][perm[i]];
        int inversions = 0;
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++) inversions += perm[i] > perm[j];
        res += inversions % 2 ? -term : term;
    } while (next_permutation(perm.begin(), perm.end()));
    return res;
}

Mat rand_int_mat(int n, int m, int cap) {
    Mat a(n, vector<double>(m, 0));
    if (cap >= min(n, m)) {
        for (auto& row : a)
            for (auto& x : row) x = (double)test::rand_int(-3, 3);
        return a;
    }
    Mat l(n, vector<double>(cap)), r(cap, vector<double>(m));
    for (auto& row : l)
        for (auto& x : row) x = (double)test::rand_int(-2, 2);
    for (auto& row : r)
        for (auto& x : row) x = (double)test::rand_int(-2, 2);
    for (int i = 0; i < n; i++)
        for (int k = 0; k < cap; k++)
            for (int j = 0; j < m; j++) a[i][j] += l[i][k] * r[k][j];
    return a;
}

vector<double> mul(const Mat& a, const vector<double>& x) {
    vector<double> y(a.size(), 0);
    for (size_t i = 0; i < a.size(); i++)
        for (size_t j = 0; j < x.size(); j++) y[i] += a[i][j] * x[j];
    return y;
}

double max_diff(const vector<double>& a, const vector<double>& b) {
    double d = 0;
    for (size_t i = 0; i < a.size(); i++) d = max(d, fabs(a[i] - b[i]));
    return d;
}

int main() {
    for (int it = 0; it < test::iters(3000); it++) {
        int n = (int)test::rand_int(0, 5), m = (int)test::rand_int(0, 5);
        if (n == 0) m = 0;
        Mat a = rand_int_mat(n, m, (int)test::rand_int(0, 5));
        int r = exact_rank(a);
        CHECK_EQ(rank_real(a), r);

        vector<double> b(n);
        if (it % 2) {
            vector<double> x0(m);
            for (auto& x : x0) x = (double)test::rand_int(-3, 3);
            b = mul(a, x0);
        } else {
            for (auto& x : b) x = (double)test::rand_int(-3, 3);
        }
        Mat ab = a;
        for (int i = 0; i < n; i++) ab[i].push_back(b[i]);
        bool solvable = exact_rank(ab) == r;
        vector<double> x;
        int got = solve_linear_real(a, b, x);
        CHECK_EQ(got, solvable ? r : -1);
        if (solvable) {
            CHECK_EQ((int)x.size(), m);
            CHECK(max_diff(mul(a, x), b) < 1e-6);
        }

        Mat sq = rand_int_mat(n, n, (int)test::rand_int(0, 5));
        double det = leibniz_det(sq);
        CHECK(fabs(determinant_real(sq) - det) < 1e-6 * max(1.0, fabs(det)));
        auto inv = inverse_real(sq);
        CHECK_EQ(inv.has_value(), fabs(det) > 0.5);  // integer determinant
        if (inv)
            for (int j = 0; j < n; j++) {
                vector<double> col(n), e(n, 0);
                for (int i = 0; i < n; i++) col[i] = (*inv)[i][j];
                e[j] = 1;
                CHECK(max_diff(mul(sq, col), e) < 1e-6);
            }
    }
    // larger well-conditioned systems: recover x0
    for (int it = 0; it < test::iters(30); it++) {
        int n = (int)test::rand_int(1, 60);
        Mat a(n, vector<double>(n));
        for (int i = 0; i < n; i++) {
            for (auto& x : a[i]) x = test::rand_real(-1, 1);
            a[i][i] += n;  // diagonally dominant
        }
        vector<double> x0(n), x;
        for (auto& v : x0) v = test::rand_real(-100, 100);
        CHECK_EQ(solve_linear_real(a, mul(a, x0), x), n);
        CHECK(max_diff(x, x0) < 1e-7);
        auto inv = inverse_real(a);
        CHECK(inv.has_value());
        CHECK(max_diff(mul(*inv, mul(a, x0)), x0) < 1e-7);
    }
    // partial pivoting: a tiny leading entry must not be used as the pivot
    {
        Mat a{{1e-12, 1}, {1, 1}};
        vector<double> x;
        CHECK_EQ(solve_linear_real(a, {1, 2}, x), 2);
        CHECK(fabs(x[0] - 1) < 1e-9 && fabs(x[1] - 1) < 1e-9);
        CHECK(fabs(determinant_real(a) - (1e-12 - 1)) < 1e-12);
    }
    test::pass();
}
