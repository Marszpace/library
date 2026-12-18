#include "test-utils.h"
#include "number-theory/min-of-mod-linear.h"

long long rnd(long long lo, long long hi) { return test::rand_int(lo, hi); }

int main() {
    for (long long m = 1; m <= 24; m++)  // exhaustive
        for (long long a = 0; a < m; a++)
            for (long long b = 0; b < m; b++) {
                long long best = LLONG_MAX;
                for (long long n = 1; n <= 2 * m + 2; n++) {
                    best = min(best, (a * (n - 1) + b) % m);
                    CHECK_EQ(mod_linear_min(n, m, a, b), best);
                }
                for (long long l = 0; l <= m; l++)
                    for (long long r = l; r <= m; r++) {
                        long long want = -1;
                        for (long long x = 0; x < m && want == -1; x++)  // period m
                            if (l <= (a * x + b) % m && (a * x + b) % m < r) want = x;
                        CHECK_EQ(mod_linear_first(m, a, b, l, r), want);
                    }
            }
    for (int it = 0; it < test::iters(3000); it++) {  // big m, short ranges vs brute
        long long m = rnd(1, it % 2 ? (long long)1e9 : (long long)4e18), n = rnd(1, 2000);
        long long a = rnd(-m, 2 * min(m, (long long)1e18)), b = rnd(-m, m);
        if (it % 5 == 0) a = m - rnd(1, 3);  // values that fall slowly
        long long am = (a % m + m) % m, bm = (b % m + m) % m, best = LLONG_MAX, arg = -1;
        for (long long x = 0; x < n; x++) {
            long long v = (long long)(((__int128)am * x + bm) % m);
            if (v < best) best = v, arg = x;
        }
        CHECK_EQ(mod_linear_min(n, m, a, b), best);
        CHECK_EQ(mod_linear_first(m, a, b, best, best + 1), arg);
        long long l = rnd(-5, m), r = rnd(l, m + 5);  // any hit must be correct and first
        long long x = mod_linear_first(m, a, b, l, r);
        if (x != -1) {
            long long v = (long long)(((__int128)am * x + bm) % m);
            CHECK(l <= v && v < r);
            for (long long y = max(0LL, x - 2000); y < x; y++) {
                long long w = (long long)(((__int128)am * y + bm) % m);
                CHECK(!(l <= w && w < r));
            }
        } else {
            CHECK(max(l, 0LL) >= min(r, m) || gcd(am, m) > 1);
        }
    }
    for (int it = 0; it < test::iters(300); it++) {  // huge n: the min over a full period
        long long m = rnd(1, (long long)1e9), a = rnd(0, m - 1), b = rnd(0, m - 1);
        if (it % 2) m = rnd(4, (long long)1e18), a = m - rnd(1, 3), b = rnd(0, m - 1);  // slow fall
        long long g = gcd(a, m);
        CHECK_EQ(mod_linear_min(m, m, a, b), b % g);  // all of b + g Z mod m are hit
        CHECK_EQ(mod_linear_min((long long)4e18, m, a, b), b % g);
    }
    test::pass();
}
