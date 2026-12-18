#include "test-utils.h"
#include "math/modint.h"
#include "number-theory/floor-sum.h"

using mint = Mint<998244353>;

long long floor_div_brute(long long a, long long b) { return a / b - ((a % b != 0) && ((a < 0) != (b < 0))); }

long long rnd(long long lo, long long hi) { return test::rand_int(lo, hi); }

int main() {
    // floor_sum: signed a, b, small n
    for (int it = 0; it < test::iters(20000); it++) {
        long long n = rnd(0, 40), m = rnd(1, it % 2 ? 50 : (long long)1e9);
        long long lim = it % 3 ? 100 : (long long)1e9;
        long long a = rnd(-lim, lim), b = rnd(-lim, lim);
        long long want = 0;
        for (long long i = 0; i < n; i++) want += floor_div_brute(a * i + b, m);
        CHECK_EQ(floor_sum(n, m, a, b), want);
    }
    // universal_euclid with the free monoid (strings): the exact word
    auto cat = [](const string& x, const string& y) { return x + y; };
    for (int it = 0; it < test::iters(3000); it++) {
        long long q = rnd(1, 12), p = rnd(0, 30), r = rnd(0, q - 1);
        long long l = rnd(0, 15);
        string want;
        for (long long x = 1; x <= l; x++) {
            want += string((p * x + r) / q - (p * (x - 1) + r) / q, 'U');
            want += 'R';
        }
        CHECK_EQ(universal_euclid(p, q, r, l, string("U"), string("R"), cat, string()), want);
    }
    // universal_euclid on big inputs vs floor_sum: (count R, count U, sum of U-count at each R)
    using Node = array<long long, 3>;
    auto op = [](const Node& A, const Node& B) {
        return Node{A[0] + B[0], A[1] + B[1], A[2] + B[2] + A[1] * B[0]};
    };
    for (int it = 0; it < test::iters(3000); it++) {
        // sizes keep the sum (about p l^2 / 2q) inside long long
        long long q = rnd((long long)1e8, (long long)1e9), p = rnd(0, (long long)1e9);
        long long r = rnd(0, q - 1), l = rnd(0, (long long)1e8);
        if (it % 2) p = rnd(0, 5), q = rnd(1, 5), r = rnd(0, q - 1), l = rnd(0, (long long)1e9);
        Node got = universal_euclid(p, q, r, l, Node{0, 1, 0}, Node{1, 0, 0}, op, Node{0, 0, 0});
        CHECK_EQ(got[0], l);
        CHECK_EQ(got[1], (long long)(((__int128)p * l + r) / q));
        CHECK_EQ(got[2], floor_sum(l + 1, q, p, r));  // x = 0 adds floor(r / q) = 0
    }
    // floor_power_sums vs brute
    for (int it = 0; it < test::iters(1500); it++) {
        long long n = rnd(0, 40), a = rnd(0, 30), b = rnd(0, 60);
        long long c = rnd(1, 25);
        int k1 = (int)rnd(0, 3), k2 = (int)rnd(0, 3);
        auto got = floor_power_sums<mint>(n, a, b, c, k1, k2);
        CHECK_EQ((int)got.size(), k1 + 1);
        for (int i = 0; i <= k1; i++)
            for (int j = 0; j <= k2; j++) {
                mint want = 0;
                for (long long x = 0; x < n; x++) want += mint(x).pow(i) * mint((a * x + b) / c).pow(j);
                CHECK_EQ(got[i][j].val(), want.val());
            }
    }
    // big n: the (0, 1) and (0, 0) entries against floor_sum
    for (int it = 0; it < test::iters(300); it++) {
        long long n = rnd(0, (long long)1e9), c = rnd(1, (long long)1e9);
        long long a = rnd(0, c - 1), b = rnd(0, c - 1);
        auto got = floor_power_sums<mint>(n, a, b, c, 1, 2);
        CHECK_EQ(got[0][0].val(), mint(n).val());
        CHECK_EQ(got[0][1].val(), mint(floor_sum(n, c, a, b)).val());
        CHECK_EQ(got[1][0].val(), mint((__int128)n * (n - 1) / 2).val());
    }
    test::pass();
}
