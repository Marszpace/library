#include "test-utils.h"
#include "math/modint.h"
#include "poly/sum-of-powers.h"

using mint = Mint<998244353>;

int main() {
    for (int it = 0; it < test::iters(300); it++) {
        int K = (int)test::rand_int(0, 60);
        unsigned long long n = test::rand_int(0, 200);
        auto S = power_sums_table<mint>(n, K);
        for (int k = 0; k <= K; k++) {
            mint want = 0;
            for (unsigned long long i = 0; i < n; i++) want += mint(i).pow(k);
            CHECK_EQ(S[k], want);
        }
        int d = (int)test::rand_int(0, 40);
        auto pw = powers_table<mint>(d + 1, d);
        for (int i = 0; i <= d + 1; i++) CHECK_EQ(pw[i], mint(i).pow(d));
        vector<mint> vals(d + 1);  // arbitrary polynomial values
        for (auto& x : vals) x = (int)test::rand_int(0, 998244352);
        if (it % 3 == 0) vals = vector<mint>(pw.begin(), pw.begin() + d + 1);
        // extend P to more points by interpolation, then brute-force the sums
        unsigned long long m = test::rand_int(0, 150);
        vector<mint> P(m + 1);
        for (unsigned long long i = 0; i <= m; i++) P[i] = interpolate_iota(vals, mint(i));
        mint r = it % 5 == 0 ? mint(0) : it % 5 == 1 ? mint(1) : mint((int)test::rand_int(0, 998244352));
        mint want = 0, rp = 1;
        for (unsigned long long i = 0; i < m; i++) want += rp * P[i], rp *= r;
        CHECK_EQ(sum_exp_times_poly(r, vals, m), want);
        if (r == mint(1)) CHECK_EQ(sum_of_polynomial(vals, m), want);
        CHECK_EQ(sum_exp_times_poly(r, vals, 0), mint(0));
        // huge n (past p - 1, so r^n needs the Fermat reduction): S(n + 1) - S(n) = r^n P(n)
        unsigned long long big = test::rand_int(998244352ULL, (unsigned long long)1e18);
        mint diff = sum_exp_times_poly(r, vals, big + 1) - sum_exp_times_poly(r, vals, big);
        CHECK_EQ(diff, r.pow((long long)big) * interpolate_iota(vals, mint(big % 998244353)));
    }
    // limit: sum_{i>=0} r^i i^d against the closed form r / (1 - r)^2 for d = 1, 1/(1-r) for d = 0
    for (int it = 0; it < 50; it++) {
        mint r = (int)test::rand_int(2, 998244352);
        CHECK_EQ(sum_exp_times_poly_limit(r, powers_table<mint>(1, 0)), (mint(1) - r).inv());
        CHECK_EQ(sum_exp_times_poly_limit(r, powers_table<mint>(2, 1)), r / ((mint(1) - r) * (mint(1) - r)));
        CHECK_EQ(sum_exp_times_poly_limit(mint(0), powers_table<mint>(3, 2)), mint(0));
        CHECK_EQ(sum_exp_times_poly_limit(mint(0), powers_table<mint>(1, 0)), mint(1));
    }
    // huge n with r = 1: sum_{i<n} i = n(n-1)/2
    unsigned long long n = (unsigned long long)1e18;
    CHECK_EQ(sum_of_polynomial(powers_table<mint>(2, 1), n), mint((__int128)n * (n - 1) / 2));
    test::pass();
}
