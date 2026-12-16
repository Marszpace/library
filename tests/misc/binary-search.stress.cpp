#include "test-utils.h"
#include "misc/binary-search.h"

int main() {
    for (long long it = 0; it < test::iters(20000); it++) {
        // Random monotone predicate on [lo, hi): true from threshold t on (t may be outside).
        long long lo = test::rand_int(-50LL, 50LL), hi = lo + test::rand_int(0LL, 60LL);
        long long t = test::rand_int(lo - 3, hi + 3);
        long long calls_outside = 0;
        auto pred = [&](long long x) {
            if (x < lo || x >= hi) calls_outside++;
            return x >= t;
        };
        long long expect_first = clamp(t, lo, hi);
        CHECK_EQ(first_true(lo, hi, pred), expect_first);
        // last_true on the mirrored predicate (true up to t - 1).
        auto pred2 = [&](long long x) {
            if (x < lo || x >= hi) calls_outside++;
            return x < t;
        };
        CHECK_EQ(last_true(lo, hi, pred2), clamp(t, lo, hi) - 1);
        CHECK_EQ(calls_outside, 0LL);
    }
    // Huge ranges: no overflow in the midpoint, works with int and long long.
    CHECK_EQ(first_true(LLONG_MIN, LLONG_MAX, [](long long x) { return x >= 123; }), 123LL);
    CHECK_EQ(first_true(INT_MIN, INT_MAX, [](int x) { return x >= -7; }), -7);
    CHECK_EQ(last_true(0LL, (long long)2e18, [](long long x) { return x <= (long long)1e18; }), (long long)1e18);
    long long n = 999999999999LL;
    long long s = first_true(0LL, 2000000LL, [&](long long m) { return m * m >= n; });
    CHECK(s * s >= n && (s - 1) * (s - 1) < n);
    // Empty range.
    CHECK_EQ(first_true(5, 5, [](int) { return true; }), 5);
    CHECK_EQ(last_true(5, 5, [](int) { return true; }), 4);
    // Real version.
    double r = first_true_real(0.0, 10.0, [](double x) { return x * x >= 2; });
    CHECK(fabs(r - sqrt(2.0)) < 1e-9);
    test::pass();
}
