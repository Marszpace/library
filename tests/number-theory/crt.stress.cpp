#include "test-utils.h"
#include "number-theory/crt.h"

int main() {
    // Small moduli against brute force over [0, lcm).
    for (long long it = 0; it < test::iters(5000); it++) {
        int k = test::rand_int(0, 4);
        vector<long long> r(k), m(k);
        long long L = 1;
        for (int i = 0; i < k; i++) {
            m[i] = test::rand_int(1, 12);
            r[i] = test::rand_int(-30LL, 30LL);
            L = lcm(L, m[i]);
        }
        auto [x, M] = crt(r, m);
        long long brute = -1;
        for (long long c = 0; c < L && brute < 0; c++) {
            bool ok = true;
            for (int i = 0; i < k; i++) ok &= ((c - r[i]) % m[i] + m[i]) % m[i] == 0;
            if (ok) brute = c;
        }
        if (brute < 0) {
            CHECK_EQ(M, -1LL);
        } else {
            CHECK_EQ(M, L);
            CHECK_EQ(x, brute);
        }
    }
    // Large coprime moduli with a planted answer near the 1e18 range.
    for (long long it = 0; it < test::iters(3000); it++) {
        vector<long long> m = {999999937, 1000000007};  // product ~1e18
        if (it % 2) m = {1000003LL * 2, 1000003LL * 3, 999983};  // non-coprime: lcm = 6 * 1000003 * 999983
        long long L = 1;
        for (long long v : m) L = lcm(L, v);
        long long x = test::rand_int(0LL, L - 1);
        vector<long long> r;
        for (long long v : m) r.push_back(x % v + v * test::rand_int(-3, 3));
        auto [y, M] = crt(r, m);
        CHECK_EQ(M, L);
        CHECK_EQ(y, x);
    }
    CHECK(crt({}, {}) == make_pair(0LL, 1LL));
    CHECK(crt({1, 2}, {4, 6}) == make_pair(-1LL, -1LL));
    test::pass();
}
