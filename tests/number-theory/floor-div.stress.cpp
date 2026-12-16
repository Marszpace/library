#include "test-utils.h"
#include "number-theory/floor-div.h"

int main() {
    for (long long it = 0; it < test::iters(100000); it++) {
        long long lim = it % 2 ? (long long)1e18 : 20;
        long long a = test::rand_int(-lim, lim), b = test::rand_int(-lim, lim);
        if (b == 0) continue;
        // Reference: exact rational floor via __int128 and adjustment.
        __int128 q = (__int128)a / b;
        if ((__int128)q * b > a && b > 0) q--;
        if ((__int128)q * b < a && b < 0) q--;
        long long f = floor_div(a, b), c = ceil_div(a, b);
        CHECK_EQ((__int128)f, q);
        CHECK((__int128)f * b <= a || b < 0);
        CHECK_EQ(c, a % b == 0 ? f : f + 1);
    }
    CHECK_EQ(floor_div(-7, 2), -4LL);
    CHECK_EQ(ceil_div(-7, 2), -3LL);
    CHECK_EQ(ceil_div(7, 2), 4LL);
    CHECK_EQ(floor_div(7, -2), -4LL);
    for (long long n = 0; n <= 3000; n++) {
        auto blocks = quotient_blocks(n);
        long long expect_l = 1;
        for (auto [q, l, r] : blocks) {
            CHECK_EQ(l, expect_l);
            CHECK(l < r);
            for (long long i = l; i < r; i++) CHECK_EQ(n / i, q);
            if (r <= n) CHECK(n / r != q);
            expect_l = r;
        }
        CHECK_EQ(expect_l, n + 1);
    }
    long long big = 1000000000000LL;
    auto blocks = quotient_blocks(big);
    CHECK(blocks.size() < 2000001);
    test::pass();
}
