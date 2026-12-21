#include "test-utils.h"
#include "misc/bit-tricks.h"

using ull = unsigned long long;

int main() {
    for (int n = 0; n <= 10; n++) {
        for (ull mask = 0; mask < (1ULL << n); mask++) {
            vector<ull> sub, want_sub, sup, want_sup;
            for_each_submask(mask, [&](ull s) { sub.push_back(s); });
            for_each_supermask(mask, n, [&](ull s) { sup.push_back(s); });
            for (ull s = (1ULL << n); s-- > 0;)
                if ((s & mask) == s) want_sub.push_back(s);
            for (ull s = 0; s < (1ULL << n); s++)
                if ((s & mask) == mask) want_sup.push_back(s);
            CHECK_EQ(sub, want_sub);
            CHECK_EQ(sup, want_sup);
        }
        for (int k = 0; k <= n + 1; k++) {
            vector<ull> got, want;
            for_each_combination(n, k, [&](ull s) { got.push_back(s); });
            for (ull s = 0; s < (1ULL << n); s++)
                if (popcount(s) == k) want.push_back(s);
            CHECK_EQ(got, want);
        }
    }
    // Gosper on random 64-bit values: next larger with the same popcount
    for (long long it = 0; it < test::iters(100000); it++) {
        ull x = test::rng()() >> test::rand_int(1, 63);
        if (x == 0 || countl_zero(x) == 0) continue;
        ull y = next_combination(x);
        CHECK(y > x && popcount(y) == popcount(x));
        if (x < (1ULL << 20)) {
            ull z = x + 1;
            while (popcount(z) != popcount(x)) z++;
            CHECK_EQ(y, z);
        }
    }
    CHECK_EQ(next_combination(0b0111ULL), 0b1011ULL);
    CHECK_EQ(next_combination(0b1100ULL), 0b10001ULL);
    // Gray code: a bijection whose neighbours differ in one bit
    for (ull i = 0; i < 5000; i++) {
        CHECK_EQ(gray_decode(gray_code(i)), i);
        CHECK_EQ(popcount(gray_code(i) ^ gray_code(i + 1)), 1);
    }
    for (long long it = 0; it < test::iters(10000); it++) {
        ull x = test::rng()();
        CHECK_EQ(gray_decode(gray_code(x)), x);
        CHECK_EQ(gray_code(gray_decode(x)), x);
    }
    test::pass();
}
