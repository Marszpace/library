#include "test-utils.h"
#include "math/modint.h"
#include "math/lagrange-interpolation.h"
#include "poly/taylor-shift.h"

using mint = Mint<998244353>;

mint horner(const vector<mint>& a, mint x) {
    mint r = 0;
    for (int i = (int)a.size() - 1; i >= 0; i--) r = r * x + a[i];
    return r;
}

int main() {
    for (int it = 0; it < test::iters(400); it++) {
        int n = (int)test::rand_int(0, it % 10 ? 40 : 500);
        vector<mint> a(n);
        for (auto& x : a) x = (int)test::rand_int(0, 998244352);
        mint c = (int)test::rand_int(0, 998244352);
        auto b = taylor_shift(a, c);
        CHECK_EQ((int)b.size(), n);
        for (int q = 0; q < 3; q++) {  // b(x) = a(x + c)
            mint x = (int)test::rand_int(0, 998244352);
            CHECK_EQ(horner(b, x), horner(a, x + c));
        }
        if (n == 0) continue;
        vector<mint> ys(n);
        for (int i = 0; i < n; i++) ys[i] = horner(a, mint(i));
        int m = (int)test::rand_int(0, 300);
        // c near 0 or near p wraps onto the sample points
        long long cs[] = {test::rand_int(0, 998244352), test::rand_int(0, n + 5), 998244353LL - test::rand_int(1, n + 5)};
        for (long long cv : cs) {
            mint cm = cv;
            auto v = shift_sampling_points(ys, cm, m);
            for (int k = 0; k < m; k++) CHECK_EQ(v[k], horner(a, cm + mint(k)));
        }
    }
    test::pass();
}
