#include "test-utils.h"
#include "number-theory/primitive-root.h"

int main() {
    for (ull m = 1; m <= 3000; m++) {
        ull phi = 0;
        for (ull x = 0; x < m; x++) phi += gcd(x, m) == 1;
        // brute: does some g reach phi(m) distinct powers?
        auto order = [&](ull g) {
            ull k = 1, cur = g % m;
            while (cur != 1 % m) cur = cur * g % m, k++;
            return k;
        };
        long long smallest = -1;
        for (ull g = 0; g < m && smallest == -1; g++)
            if (gcd(g, m) == 1 && order(g) == phi) smallest = (long long)g;
        if (m == 1) smallest = 0;
        CHECK_EQ(primitive_root(m), smallest);
    }
    for (long long it = 0; it < test::iters(300); it++) {  // big primes
        ull p = (ull)test::rand_int(2LL, (long long)1e18);
        while (!is_prime(p)) p++;
        ull g = (ull)primitive_root(p);
        for (auto [q, e] : prime_factor_counts(p - 1)) CHECK(mod_pow(g, (p - 1) / q, p) != 1);
    }
    test::pass();
}
