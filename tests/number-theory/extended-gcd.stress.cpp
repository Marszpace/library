#include "test-utils.h"
#include "number-theory/extended-gcd.h"

int main() {
    for (long long it = 0; it < test::iters(50000); it++) {
        long long lim = it % 3 == 0 ? (long long)4e18 : it % 3 == 1 ? 1000000 : 10;
        long long a = test::rand_int(-lim, lim), b = test::rand_int(-lim, lim);
        auto [g, x, y] = ext_gcd(a, b);
        CHECK_EQ(g, (long long)std::gcd(a, b));
        CHECK((__int128)a * x + (__int128)b * y == g);
        if (a != 0 && b != 0) {
            CHECK(x >= -llabs(b) && x <= llabs(b));
            CHECK(y >= -llabs(a) && y <= llabs(a));
        }
    }
    CHECK(ext_gcd(0, 0) == (array<long long, 3>{0, 1, 0}));
    for (long long it = 0; it < test::iters(3000); it++) {
        long long m = test::rand_int(1, 60);
        long long a = test::rand_int(-200LL, 200LL), b = test::rand_int(-200LL, 200LL);
        // Inverse.
        long long inv = mod_inverse(a, m), brute_inv = -1;
        for (long long x = 0; x < m && brute_inv < 0; x++)
            if (((a % m + m) * x) % m == 1 % m) brute_inv = x;
        CHECK_EQ(inv, brute_inv);
        // Linear congruence: compare the full solution set in [0, m).
        auto [x0, step] = linear_congruence(a, b, m);
        vector<long long> sols, got;
        for (long long x = 0; x < m; x++)
            if ((((__int128)a * x - b) % m + m) % m == 0) sols.push_back(x);
        if (x0 >= 0) {
            CHECK(0 <= x0 && x0 < step);
            for (long long x = x0; x < m; x += step) got.push_back(x);
        }
        CHECK_EQ(got, sols);
    }
    // Large modulus inverse.
    long long m = 1000000000000000003LL, a = 123456789123456789LL;
    long long inv = mod_inverse(a, m);
    CHECK((__int128)a * inv % m == 1);
    test::pass();
}
