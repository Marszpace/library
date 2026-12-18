#include "test-utils.h"
#include "math/modint.h"
#include "number-theory/prime-counting.h"
#include "number-theory/sieve.h"

using mint = Mint<998244353>;

int main() {
    LinearSieve sv(200000);
    vector<long long> pi(sv.n + 1), psum(sv.n + 1), psq(sv.n + 1);
    for (int v = 2; v <= sv.n; v++) {
        bool p = sv.is_prime(v);
        pi[v] = pi[v - 1] + p, psum[v] = psum[v - 1] + (p ? v : 0);
        psq[v] = (psq[v - 1] + (p ? (long long)v * v % 998244353 : 0)) % 998244353;
    }
    for (int it = 0; it < test::iters(400); it++) {
        long long n = it < 100 ? it + 1 : test::rand_int(1LL, (long long)sv.n);
        CHECK_EQ(prime_count(n), pi[n]);
        auto cnt = lucy_prime_sums<long long>(n, [](long long v) { return v - 1; }, [](long long) { return 1LL; });
        auto sum = lucy_prime_sums<long long>(n, [](long long v) { return v * (v + 1) / 2 - 1; },
                                              [](long long p) { return p; });
        auto sq = lucy_prime_sums<mint>(  // g(i) = i^2, mod
            n, [](long long v) { return mint((__int128)v * (v + 1) * (2 * v + 1) / 6) - 1; },
            [](long long p) { return mint(p) * p; });
        for (long long v : cnt.keys()) {
            CHECK_EQ(cnt[v], pi[v]);
            CHECK_EQ(sum[v], psum[v]);
            CHECK_EQ(sq[v].val(), (unsigned)psq[v]);
        }
    }
    CHECK_EQ(prime_count((long long)1e9), 50847534LL);
    CHECK_EQ(prime_count((long long)1e10), 455052511LL);
    test::pass();
}
