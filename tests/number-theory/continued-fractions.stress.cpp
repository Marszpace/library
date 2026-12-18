#include "test-utils.h"
#include "number-theory/continued-fractions.h"

long long rnd(long long lo, long long hi) { return test::rand_int(lo, hi); }

int main() {
    for (int it = 0; it < test::iters(20000); it++) {
        long long lim = it % 3 ? 60 : (long long)1e18;
        long long q = rnd(1, lim), p = rnd(-lim, lim);
        auto a = continued_fraction(p, q);
        CHECK(!a.empty());
        for (size_t i = 1; i < a.size(); i++) CHECK(a[i] >= 1);
        if (a.size() >= 2) CHECK(a.back() >= 2);
        auto c = convergents(a);
        long long g = gcd(p, q);
        CHECK(c.back() == pair(p / g, q / g));
        for (size_t i = 0; i < c.size(); i++) {
            CHECK(c[i].second >= 1);
            if (i) {  // consecutive convergents are adjacent: h_i k_{i-1} - h_{i-1} k_i = (-1)^(i+1)
                __int128 det = (__int128)c[i].first * c[i - 1].second - (__int128)c[i - 1].first * c[i].second;
                CHECK(det == (i % 2 ? 1 : -1));
            }
        }
    }
    for (int it = 0; it < test::iters(5000); it++) {  // limit_denominator vs every denominator
        long long q = rnd(1, 80), p = rnd(-200, 200), n = rnd(1, 40);
        pair<long long, long long> best{0, 0};
        auto better = [&](long long x, long long y) {  // x/y beats best?
            if (best.second == 0) return true;
            __int128 d1 = (__int128)x * q - (__int128)p * y, d2 = (__int128)best.first * q - (__int128)p * best.second;
            d1 = d1 < 0 ? -d1 : d1, d2 = d2 < 0 ? -d2 : d2;
            __int128 l = d1 * best.second, r = d2 * y;
            if (l != r) return l < r;
            if (y != best.second) return y < best.second;
            return (__int128)x * best.second < (__int128)best.first * y;
        };
        for (long long y = 1; y <= n; y++)
            for (long long x = -300; x <= 300; x++)
                if (gcd(x, y) == 1 && better(x, y)) best = {x, y};
        CHECK(limit_denominator(p, q, n) == best);
    }
    test::pass();
}
