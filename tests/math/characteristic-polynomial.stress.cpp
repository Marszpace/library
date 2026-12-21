#include <bits/stdc++.h>
using namespace std;
#include "math/modint.h"
#include "math/gauss-mod.h"
#include "math/characteristic-polynomial.h"
#include "test-utils.h"

template <class T>
T eval(const vector<T>& p, T x) {
    T r = 0;
    for (int i = (int)p.size() - 1; i >= 0; i--) r = r * x + p[i];
    return r;
}

template <class T>
void run(unsigned mod) {
    for (int it = 0; it < test::iters(1500); it++) {
        int n = (int)test::rand_int(0, it % 10 ? 7 : 40);
        int density = (int)test::rand_int(0, 100);
        vector<vector<T>> a(n, vector<T>(n, T(0)));
        for (auto& row : a)
            for (auto& x : row)
                if (test::rand_int(0, 99) < density) x = (long long)test::rand_int(0LL, (long long)mod - 1);
        vector<T> p = characteristic_polynomial(a);
        CHECK_EQ((int)p.size(), n + 1);
        CHECK(p[n] == T(1));
        // det(xI - A) at several points (all n + 1 points when the field is large enough)
        for (int k = 0; k < min<long long>(n + 1, mod); k++) {
            T x = mod > 1000 ? T((long long)test::rand_int(0LL, (long long)mod - 1)) : T(k);
            auto b = a;
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) b[i][j] = -b[i][j];
                b[i][i] += x;
            }
            CHECK(eval(p, x) == determinant(b));
        }
    }
}

int main() {
    run<Mint<998244353>>(998244353);
    run<Mint<3>>(3);
    // companion matrix of x^3 - 2x^2 + 5x - 7: the polynomial comes back
    using mint = Mint<998244353>;
    vector<vector<mint>> c{{0, 0, 7}, {1, 0, -5}, {0, 1, 2}};
    CHECK((characteristic_polynomial(c) == vector<mint>{-7, 5, -2, 1}));
    test::pass();
}
