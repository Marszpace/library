#include "test-utils.h"
#include "number-theory/multiplicative-order.h"

int main() {
    for (ull m = 1; m <= 600; m++)
        for (ull a = 0; a < m; a++) {
            if (gcd(a, m) != 1) continue;
            ull k = 1, cur = a % m;
            while (cur != 1 % m) cur = cur * a % m, k++;
            CHECK_EQ(multiplicative_order(a, m), k);
        }
    for (long long it = 0; it < test::iters(500); it++) {  // big: a^ord = 1 and no proper divisor works
        ull m = (ull)test::rand_int(2LL, (long long)1e18), a = (ull)test::rand_int(1LL, (long long)1e18);
        if (gcd(a % m, m) != 1) continue;
        ull ord = multiplicative_order(a, m);
        CHECK_EQ(mod_pow(a, ord, m), 1 % m);
        for (auto [q, e] : prime_factor_counts(ord)) CHECK(mod_pow(a, ord / q, m) != 1);
    }
    test::pass();
}
