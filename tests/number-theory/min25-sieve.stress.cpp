#include "test-utils.h"
#include "math/modint.h"
#include "number-theory/min25-sieve.h"
#include "number-theory/prime-counting.h"
#include "number-theory/sieve.h"

using mint = Mint<469762049>;

int main() {
    LinearSieve sv(100000);
    auto phi = sv.phi();
    auto mu = sv.mu();
    auto divs = sv.multiplicative<long long>([](int, int e, int) { return (long long)e + 1; });
    for (int it = 0; it < test::iters(150); it++) {
        long long n = it < 30 ? it + 1 : test::rand_int(1LL, (long long)sv.n);
        auto cnt = lucy_prime_sums<long long>(n, [](long long v) { return v - 1; }, [](long long) { return 1LL; });
        auto sum = lucy_prime_sums<long long>(n, [](long long v) { return v * (v + 1) / 2 - 1; },
                                              [](long long p) { return p; });
        QuotientTable<long long> pf_phi(n), pf_mu(n), pf_d(n);
        for (long long v : cnt.keys()) pf_phi[v] = sum[v] - cnt[v], pf_mu[v] = -cnt[v], pf_d[v] = 2 * cnt[v];
        long long want_phi = 0, want_mu = 0, want_d = 0;
        for (long long i = 1; i <= n; i++) want_phi += phi[i], want_mu += mu[i], want_d += divs[i];
        CHECK_EQ(min25_sum(n, pf_phi, [](long long p, int, long long pe) { return pe / p * (p - 1); }), want_phi);
        CHECK_EQ(min25_sum(n, pf_mu, [](long long, int e, long long) { return e == 1 ? -1LL : 0LL; }), want_mu);
        CHECK_EQ(min25_sum(n, pf_d, [](long long, int e, long long) { return e + 1LL; }), want_d);
        // the LC family f(p^e) = a e + b p, mod
        mint a = (int)test::rand_int(0, 469762048), b = (int)test::rand_int(0, 469762048);
        QuotientTable<mint> pf(n);
        for (long long v : cnt.keys()) pf[v] = a * cnt[v] + b * sum[v];
        auto f = sv.multiplicative<mint>([&](int p, int e, int) { return a * e + b * p; });
        mint want = 0;
        for (long long i = 1; i <= n; i++) want += f[i];
        CHECK_EQ(min25_sum(n, pf, [&](long long p, int e, long long) { return a * e + b * p; }).val(), want.val());
    }
    test::pass();
}
