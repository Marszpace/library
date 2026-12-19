#include "test-utils.h"
#include "math/modint.h"
#include "poly/subset-convolution.h"

using mint = Mint<998244353>;

int main() {
    for (int it = 0; it < test::iters(400); it++) {
        int k = (int)test::rand_int(0, it % 10 ? 8 : 11), n = 1 << k;
        vector<mint> a(n), b(n);
        for (auto& x : a) x = (int)test::rand_int(0, 998244352);
        for (auto& x : b) x = (int)test::rand_int(0, 998244352);
        if (it % 5 == 0) for (auto& x : a) x = (int)test::rand_int(0, 1);
        vector<mint> want(n, 0);
        for (int s = 0; s < n; s++)
            for (int t = s;; t = (t - 1) & s) {  // t subset of s
                want[s] += a[t] * b[s ^ t];
                if (t == 0) break;
            }
        CHECK(subset_convolution(a, b) == want);
    }
    vector<long long> x(1 << 6), y(1 << 6);  // integer T
    for (auto& v : x) v = test::rand_int(-50, 50);
    for (auto& v : y) v = test::rand_int(-50, 50);
    auto z = subset_convolution(x, y);
    for (int s = 0; s < 64; s++) {
        long long w = 0;
        for (int t = 0; t < 64; t++)
            if ((t & s) == t) w += x[t] * y[s ^ t];
        CHECK_EQ(z[s], w);
    }
    test::pass();
}
