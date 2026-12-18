#include "test-utils.h"
#include "number-theory/discrete-log.h"

int main() {
    for (ull m = 1; m <= 60; m++)  // exhaustive
        for (ull x = 0; x < m; x++)
            for (ull y = 0; y < m; y++) {
                long long best = -1;
                ull cur = 1 % m;  // x^k, k <= 2m covers the pre-period and one period
                for (long long k = 0; k <= 2 * (long long)m && best == -1; k++, cur = cur * x % m)
                    if (cur == y) best = k;
                CHECK_EQ(discrete_log(x, y, m), best);
            }
    for (long long it = 0; it < test::iters(300); it++) {  // big: a planted exponent
        // BSGS tables of ~sqrt(m): kept small, as debug-mode binary search is linear
        ull m = (ull)test::rand_int(1LL, it % 10 ? (long long)1e5 : (long long)1e7), x = (ull)test::rand_int(0LL, (long long)m - 1);
        ull k = (ull)test::rand_int(0LL, (long long)1e9), y = mod_pow(x, k, m);
        long long got = discrete_log(x, y, m);
        CHECK(got != -1 && (ull)got <= k);
        CHECK_EQ(mod_pow(x, (ull)got, m), y);
    }
    test::pass();
}
