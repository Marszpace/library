#include "test-utils.h"
#include "number-theory/linear-diophantine.h"

long long rnd(long long lo, long long hi) { return test::rand_int(lo, hi); }

int main() {
    for (int it = 0; it < test::iters(20000); it++) {  // small: count by enumeration
        long long a = rnd(-12, 12), b = rnd(-12, 12), c = rnd(-40, 40);
        if (a == 0 && b == 0) continue;
        long long xl = rnd(-15, 15), xr = rnd(xl, 16), yl = rnd(-15, 15), yr = rnd(yl, 16);
        long long want = 0;
        for (long long x = xl; x < xr; x++)
            for (long long y = yl; y < yr; y++) want += a * x + b * y == c;
        CHECK_EQ(count_diophantine(a, b, c, xl, xr, yl, yr), want);
        auto sol = solve_diophantine(a, b, c);
        CHECK_EQ(sol.has_value(), c % gcd(a, b) == 0);
        if (sol) {
            auto [x, y, dx, dy] = *sol;
            CHECK_EQ(a * x + b * y, c);
            CHECK_EQ(a * dx + b * dy, 0LL);
            CHECK(dx > 0 || (dx == 0 && dy > 0));
            CHECK_EQ(gcd(dx, dy), 1LL);  // primitive step: no solution is skipped
            if (dx > 0) CHECK(0 <= x && x < dx);
        }
        if (a >= 1 && b >= 1) {
            long long le = 0;
            for (long long x = 0; a * x <= c; x++)
                for (long long y = 0; a * x + b * y <= c; y++) le++;
            CHECK_EQ(count_nonneg_le(a, b, c), le);
        }
    }
    for (int it = 0; it < test::iters(20000); it++) {  // big: verify algebraically
        long long lim = it % 2 ? (long long)1e18 : (long long)1e9;
        long long g = rnd(1, 1000), a = rnd(-lim, lim) / g * g, b = rnd(-lim, lim) / g * g;
        if (it % 7 == 0) a = 0;
        if (a == 0 && b == 0) b = g;
        long long c = rnd(-lim, lim) / g * g;
        auto sol = solve_diophantine(a, b, c);
        if (!sol) {
            CHECK(c % gcd(a, b) != 0);
            continue;
        }
        auto [x, y, dx, dy] = *sol;
        CHECK((__int128)a * x + (__int128)b * y == c);
        CHECK((__int128)a * dx + (__int128)b * dy == 0);
        // the k range of a box is exactly the k landing inside it
        long long xl = rnd(-(long long)2e18, (long long)2e18), xr = rnd(xl, (long long)2e18);
        long long yl = rnd(-(long long)2e18, (long long)2e18), yr = rnd(yl, (long long)2e18);
        auto [lo, hi] = diophantine_k_range(*sol, xl, xr, yl, yr);
        auto inside = [&](long long k) {
            __int128 X = x + (__int128)k * dx, Y = y + (__int128)k * dy;
            return xl <= X && X < xr && yl <= Y && Y < yr;
        };
        if (lo < hi) {
            CHECK(inside(lo) && inside(hi - 1));
            CHECK(!inside(lo - 1) && !inside(hi));
        } else {
            CHECK_EQ(lo, hi);
            for (long long k : {(long long)-1, 0LL, 1LL}) CHECK(!inside(k));
        }
    }
    for (int it = 0; it < test::iters(300); it++) {  // count_nonneg_le vs a column sum
        long long a = rnd(1, 1000), b = rnd(1, (long long)1e9), c = rnd(-5, (long long)1e6);
        long long want = 0;
        for (long long x = 0; a * x <= c; x++) want += (c - a * x) / b + 1;
        CHECK_EQ(count_nonneg_le(a, b, c), want);
    }
    test::pass();
}
