#include "test-utils.h"
#include "math/modint.h"
#include "math/lagrange-interpolation.h"

using mint = Mint<1000000007>;  // any prime: no NTT needed

mint horner(const vector<mint>& a, mint x) {
    mint r = 0;
    for (int i = (int)a.size() - 1; i >= 0; i--) r = r * x + a[i];
    return r;
}

int main() {
    for (int it = 0; it < test::iters(1000); it++) {
        int n = (int)test::rand_int(0, 30);
        vector<mint> a(n);
        for (auto& x : a) x = (int)test::rand_int(0, 1000000006);
        vector<mint> ys(n);
        for (int i = 0; i < n; i++) ys[i] = horner(a, mint(i));
        mint x = it % 4 ? mint((int)test::rand_int(0, 1000000006)) : mint((int)test::rand_int(0, n + 2));
        CHECK_EQ(interpolate_iota(ys, x), horner(a, x));
        set<int> seen;
        vector<mint> xs, vs;
        while ((int)xs.size() < n) {
            int v = (int)test::rand_int(0, it % 2 ? 1000000006 : 60);
            if (seen.insert(v).second) xs.push_back(v), vs.push_back(horner(a, mint(v)));
        }
        CHECK_EQ(lagrange_eval(xs, vs, x), horner(a, x));
        CHECK(lagrange_coefficients(xs, vs) == a);
        auto b = values_to_binomial(ys);  // P(x) = sum b_k C(x, k)
        for (int q = 0; q < 3 && n; q++) {
            int t = (int)test::rand_int(0, 50);
            mint v = 0, binom = 1;
            for (int k = 0; k < n; k++) {
                v += b[k] * binom;
                binom = binom * mint(t - k) / mint(k + 1);
            }
            CHECK_EQ(v, horner(a, mint(t)));
        }
        CHECK(binomial_to_values(b) == ys);
    }
    test::pass();
}
