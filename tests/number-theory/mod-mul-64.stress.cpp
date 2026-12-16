#include "test-utils.h"
#include "number-theory/mod-mul-64.h"

ull naive_pow(ull a, ull e, ull m) {
    unsigned __int128 r = 1 % m;
    for (ull i = 0; i < e; i++) r = r * a % m;
    return (ull)r;
}

int main() {
    const ull MAX = ~0ULL;
    for (long long it = 0; it < test::iters(200000); it++) {
        ull m = it % 3 == 0 ? test::rand_int(1ULL, 50ULL) : test::rand_int(1ULL, MAX);
        ull a = test::rand_int(0ULL, MAX), b = test::rand_int(0ULL, MAX);
        CHECK_EQ(mod_mul(a, b, m), (ull)((unsigned __int128)a * b % m));
        ull e = test::rand_int(0ULL, 40ULL);
        CHECK_EQ(mod_pow(a, e, m), naive_pow(a, e, m));
    }
    // Fermat on large primes: a^(p-1) == 1.
    for (ull p : {998244353ULL, (1ULL << 61) - 1, 1000000000000000003ULL, 18446744073709551557ULL}) {
        for (int i = 0; i < 100; i++) {
            ull a = test::rand_int(1ULL, p - 1);
            CHECK_EQ(mod_pow(a, p - 1, p), 1ULL);
        }
    }
    CHECK_EQ(mod_pow(5, 0, 1), 0ULL);
    CHECK_EQ(mod_pow(0, 0, 7), 1ULL);
    CHECK_EQ(mod_mul(MAX, MAX, MAX), 0ULL);
    CHECK_EQ(mod_mul(MAX - 1, MAX - 1, MAX), 1ULL);
    test::pass();
}
