#include "test-utils.h"
#include "math/modint.h"
#include "poly/convolution-any-mod.h"

template <class T>
vector<T> naive(const vector<T>& a, const vector<T>& b) {
    if (a.empty() || b.empty()) return {};
    vector<T> c(a.size() + b.size() - 1);
    for (size_t i = 0; i < a.size(); i++) {
        for (size_t j = 0; j < b.size(); j++) c[i + j] += a[i] * b[j];
    }
    return c;
}

template <class mint>
void run_any(int iters) {
    for (long long it = 0; it < test::iters(iters); it++) {
        int n = test::rand_int(0, 150), m = test::rand_int(0, 150);
        bool extreme = it % 4 == 0;  // all values mod - 1
        vector<mint> a(n), b(m);
        for (auto& x : a) x = extreme ? -1 : test::rand_int(0LL, (long long)mint::mod() - 1);
        for (auto& x : b) x = extreme ? -1 : test::rand_int(0LL, (long long)mint::mod() - 1);
        CHECK(convolution_any_mod(a, b) == naive(a, b));
    }
}

int main() {
    run_any<Mint<1000000007>>(400);
    run_any<Mint<2147483647>>(200);
    run_any<Mint<998244353>>(100);
    run_any<Mint<1>>(20);
    for (long long it = 0; it < test::iters(300); it++) {
        int n = test::rand_int(0, 150), m = test::rand_int(0, 150);
        bool extreme = it % 4 == 0;
        auto gen = [&] { return extreme ? ~0ULL : test::rand_int(0ULL, ~0ULL); };
        vector<unsigned long long> a(n), b(m);
        for (auto& x : a) x = gen();
        for (auto& x : b) x = gen();
        CHECK(convolution_u64(a, b) == naive(a, b));
    }
    // CRT recovers values close to the bound.
    for (int it = 0; it < 1000; it++) {
        u128 x = ((u128)test::rand_int(0ULL, (1ULL << 22) - 1) << 64) | test::rand_int(0ULL, ~0ULL);
        CHECK(ntt_crt(unsigned(x % NTT_P0), unsigned(x % NTT_P1), unsigned(x % NTT_P2)) == x);
    }
    // Large extreme inputs: (2^64 - 1)^2 = 1 (mod 2^64), so c[k] = number of pairs.
    {
        int n = 1 << 14, m = 10000;
        auto c = convolution_u64(vector<unsigned long long>(n, ~0ULL), vector<unsigned long long>(m, ~0ULL));
        for (int k = 0; k < n + m - 1; k++) CHECK_EQ(c[k], (unsigned long long)min({k + 1, n, m, n + m - 1 - k}));
        using mint = Mint<1000000007>;
        auto d = convolution_any_mod(vector<mint>(n, -1), vector<mint>(m, -1));
        for (int k = 0; k < n + m - 1; k++) CHECK_EQ(d[k], mint(min({k + 1, n, m, n + m - 1 - k})));
    }
    test::pass();
}
