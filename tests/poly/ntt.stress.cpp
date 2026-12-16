#include "test-utils.h"
#include "math/modint.h"
#include "math/dynamic-modint.h"
#include "poly/ntt.h"

template <class mint>
vector<mint> naive(const vector<mint>& a, const vector<mint>& b) {
    if (a.empty() || b.empty()) return {};
    vector<mint> c(a.size() + b.size() - 1);
    for (size_t i = 0; i < a.size(); i++) {
        for (size_t j = 0; j < b.size(); j++) c[i + j] += a[i] * b[j];
    }
    return c;
}

template <class mint>
void run(int iters, int max_n) {
    auto rand_poly = [](int n) {
        vector<mint> v(n);
        for (auto& x : v) x = test::rand_int(0LL, (long long)mint::mod() - 1);
        return v;
    };
    for (long long it = 0; it < test::iters(iters); it++) {
        int n = test::rand_int(0, max_n), m = test::rand_int(0, max_n);
        auto a = rand_poly(n), b = rand_poly(m);
        CHECK(convolution(a, b) == naive(a, b));
        // transform round trip
        int size = 1 << test::rand_int(0, 10);
        auto v = rand_poly(size), w = v;
        ntt(w, false);
        ntt(w, true);
        CHECK(v == w);
    }
}

int main() {
    run<Mint<998244353>>(300, 200);
    run<Mint<167772161>>(100, 200);
    run<Mint<469762049>>(100, 200);
    run<Mint<7340033>>(100, 200);
    // Dynamic modulus: the cached primitive root must follow the modulus.
    using dm = DynamicMint<0>;
    for (unsigned p : {998244353u, 754974721u, 998244353u}) {
        dm::set_mod(p);
        run<dm>(50, 100);
    }
    // Large: all coefficients p - 1, so c[k] = (number of pairs) * (p - 1)^2 = pairs.
    using mint = Mint<998244353>;
    int n = 1 << 15, m = 12345;
    auto c = convolution(vector<mint>(n, -1), vector<mint>(m, -1));
    CHECK_EQ((int)c.size(), n + m - 1);
    for (int k = 0; k < n + m - 1; k++) {
        int pairs = min({k + 1, n, m, n + m - 1 - k});
        CHECK_EQ(c[k], mint(pairs));
    }
    test::pass();
}
