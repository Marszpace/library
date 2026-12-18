#include "test-utils.h"
#include "math/modint.h"
#include "number-theory/du-sieve.h"

using mint = Mint<998244353>;

int main() {
    LinearSieve sv(100000);
    auto phi = sv.phi();
    auto mu = sv.mu();
    vector<long long> sphi(sv.n + 1), smu(sv.n + 1), sidphi(sv.n + 1);
    for (int i = 1; i <= sv.n; i++) {
        sphi[i] = sphi[i - 1] + phi[i], smu[i] = smu[i - 1] + mu[i];
        sidphi[i] = sidphi[i - 1] + (long long)i * phi[i];
    }
    for (int it = 0; it < test::iters(200); it++) {
        long long n = it < 40 ? it + 1 : test::rand_int(1LL, (long long)sv.n);
        auto tp = totient_prefix<long long>(n);
        auto mp = mobius_prefix<long long>(n);
        auto tm = totient_prefix<mint>(n);
        for (long long v : tp.keys()) {
            CHECK_EQ(tp[v], sphi[v]);
            CHECK_EQ(mp[v], smu[v]);
            CHECK_EQ(tm[v].val(), (unsigned)(sphi[v] % 998244353));
        }
        // generic: f = id * phi with g = id, h = id^2; any sieve size, including none
        long long L = test::rand_int(1LL, n + 1);
        vector<long long> small(sidphi.begin(), sidphi.begin() + L);
        auto s = du_sieve<long long>(
            n, small, [](long long v) { return v * (v + 1) / 2; },
            [](long long v) { return v * (v + 1) * (2 * v + 1) / 6; });
        for (long long v : s.keys()) CHECK_EQ(s[v], sidphi[v]);
    }
    // big values: Mertens and totient sums known exactly
    CHECK_EQ(mobius_prefix<long long>((long long)1e9)[(long long)1e9], -222LL);
    CHECK_EQ(mobius_prefix<long long>((long long)1e10)[(long long)1e10], -33722LL);
    CHECK(totient_prefix<__int128>((long long)1e9)[(long long)1e9] == (__int128)303963551173008414LL);
    test::pass();
}
