#include "test-utils.h"
#include "number-theory/mod-sqrt.h"
#include "number-theory/miller-rabin.h"

int main() {
    vector<ull> small;
    for (ull p = 2; p < 400; p++)
        if (is_prime(p)) small.push_back(p);
    for (ull p : small)  // exhaustive for small primes
        for (ull a = 0; a < p; a++) {
            bool exists = false;
            for (ull x = 0; x < p; x++) exists |= x * x % p == a;
            long long x = mod_sqrt(a, p);
            CHECK_EQ(x != -1, exists);
            if (x != -1) CHECK((ull)x <= p - (ull)x || x == 0), CHECK_EQ(mod_mul(x, x, p), a);
        }
    vector<ull> big = {998244353, 1000000007, 1000000009, (1ULL << 61) - 1, 4611686018427387847ULL};
    for (long long it = 0; it < test::iters(3000); it++) {
        ull p = it % 2 ? big[it % big.size()] : (ull)test::rand_int(2LL, (long long)4e18);
        while (!is_prime(p)) p++;
        ull a = (ull)test::rand_int(0LL, (long long)min<ull>(p - 1, (ull)4e18));
        if (it % 3 == 0) a = mod_mul(a, a, p);  // force a residue
        long long x = mod_sqrt(a, p);
        if (x == -1) CHECK_EQ(mod_pow(a, (p - 1) / 2, p), p - 1);
        else CHECK_EQ(mod_mul(x, x, p), a % p);
    }
    test::pass();
}
