#include "test-utils.h"
#include "math/modint.h"
#include "math/matrix.h"

using mint = Mint<998244353>;

template <class T>
Matrix<T> naive_mul(const Matrix<T>& a, const Matrix<T>& b) {
    Matrix<T> c(a.n, b.m);
    for (int i = 0; i < a.n; i++)
        for (int j = 0; j < b.m; j++)
            for (int k = 0; k < a.m; k++) c[i][j] += a[i][k] * b[k][j];
    return c;
}

template <class T>
Matrix<T> rand_mat(int n, int m) {
    Matrix<T> a(n, m);
    for (auto& row : a.a)
        for (auto& x : row) x = T(test::rand_int(-5, 5));
    return a;
}

int main() {
    for (long long it = 0; it < test::iters(2000); it++) {
        int n = test::rand_int(0, 6), m = test::rand_int(0, 6), k = test::rand_int(0, 6);
        auto a = rand_mat<long long>(n, m), b = rand_mat<long long>(m, k), c = rand_mat<long long>(m, k);
        CHECK_EQ((a * b).a, naive_mul(a, b).a);
        CHECK_EQ((a * (b + c)).a, (a * b + a * c).a);
        CHECK_EQ((b - c + c).a, b.a);
        CHECK_EQ((a * b).transpose().a, (b.transpose() * a.transpose()).a);
        vector<long long> v = test::rand_vec<long long>(m, -5, 5);
        Matrix<long long> vm(m, 1);
        for (int i = 0; i < m; i++) vm[i][0] = v[i];
        auto av = a * v;
        for (int i = 0; i < n; i++) CHECK_EQ(av[i], (a * vm)[i][0]);
        // pow against repeated multiplication (mod p to avoid overflow).
        int s = test::rand_int(0, 5), e = test::rand_int(0, 12);
        auto sq = rand_mat<mint>(s, s);
        auto slow = Matrix<mint>::identity(s);
        for (int i = 0; i < e; i++) slow = slow * sq;
        CHECK(sq.pow(e).a == slow.a);
        long long e1 = test::rand_int(0LL, 1LL << 40), e2 = test::rand_int(0LL, 1LL << 40);
        CHECK((sq.pow(e1) * sq.pow(e2)).a == sq.pow(e1 + e2).a);
    }
    // Fibonacci via the companion matrix, and doubles.
    Matrix<mint> fib({{1, 1}, {1, 0}});
    CHECK_EQ(fib.pow(90)[0][1].val(), (unsigned)(2880067194370816120ULL % 998244353));
    Matrix<double> rot({{0, -1}, {1, 0}});
    auto r4 = rot.pow(4);
    CHECK(fabs(r4[0][0] - 1) < 1e-12 && fabs(r4[0][1]) < 1e-12);
    test::pass();
}
