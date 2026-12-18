#include "test-utils.h"
#include "number-theory/fibonacci.h"

int main() {
    for (ull m = 1; m <= 2000; m++) {  // F mod m by simulation; period by first return to (0, 1)
        ull a = 0, b = 1 % m, period = 0;
        for (ull n = 0; n <= 6 * m + 5; n++) {
            if (n < 300 || n % 37 == 0) CHECK((fib_pair(n, m) == pair<ull, ull>(a, b)));
            if (n > 0 && !period && a == 0 && b == 1 % m) period = n;
            ull c = (a + b) % m;
            a = b, b = c;
        }
        CHECK_EQ(pisano_period(m), period);
    }
    ull big[] = {(ull)1e18, 999999999999999989ULL, 1ULL << 59, 2ULL * 3 * 5 * 7 * 11 * 13 * 17 * 19 * 23 * 29 * 31 * 37,
                 1000000007ULL * 998244353ULL, 25ULL * 25 * 25 * 25 * 25 * 25 * 25 * 25 * 25 * 25 * 25 * 25};
    for (int it = 0; it < test::iters(200); it++) {  // big m: minimal period, checked via factors
        ull m = it < 6 ? big[it] : (ull)test::rand_int(1LL, it % 2 ? (long long)1e18 : (long long)1e6);
        ull pi = pisano_period(m);
        CHECK(pi <= 6 * m);
        CHECK((fib_pair(pi, m) == pair<ull, ull>(0, 1 % m)));
        for (auto [q, cnt] : prime_factor_counts(pi)) CHECK((fib_pair(pi / q, m) != pair<ull, ull>(0, 1 % m)));
        ull n = test::rng()(), t = n % pi;  // periodicity on a random index
        CHECK(fib_pair(n, m) == fib_pair(t, m));
    }
    for (int it = 0; it < test::iters(2000); it++) {  // doubling identities, 64-bit modulus
        ull m = test::rng()() | 1, n = test::rng()() >> 1;
        auto [a, b] = fib_pair(n, m);
        auto [c, d] = fib_pair(n + 1, m);
        CHECK_EQ(c, b);
        CHECK_EQ(d, (ull)(((unsigned __int128)a + b) % m));
    }
    CHECK_EQ(fib(90, ULLONG_MAX), 2880067194370816120ULL);
    test::pass();
}
