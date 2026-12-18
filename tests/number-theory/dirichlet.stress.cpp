#include "test-utils.h"
#include "math/modint.h"
#include "number-theory/dirichlet.h"

using mint = Mint<998244353>;

vector<mint> rand_fn(int n) {
    vector<mint> f(n + 1, 0);
    for (int i = 1; i <= n; i++) f[i] = (int)test::rand_int(0, 5) ? (int)test::rand_int(0, 998244352) : 0;
    if (f[1].val() == 0) f[1] = 1;
    return f;
}

bool same(const vector<mint>& a, const vector<mint>& b) {
    if (a.size() != b.size()) return false;
    for (size_t i = 1; i < a.size(); i++)
        if (a[i].val() != b[i].val()) return false;
    return true;
}

int main() {
    for (int it = 0; it < test::iters(300); it++) {  // array versions vs divisor brute
        int n = it < 20 ? it + 1 : (int)test::rand_int(1, 600);
        auto f = rand_fn(n), g = rand_fn(n);
        vector<mint> h(n + 1, 0), zf(n + 1, 0), mf(n + 1, 0);
        for (int m = 1; m <= n; m++)
            for (int d = 1; d <= m; d++)
                if (m % d == 0) h[m] += f[d] * g[m / d], zf[m] += f[d];
        for (int d = 1; d <= n; d++)
            for (int m = d; m <= n; m += d) mf[d] += f[m];
        CHECK(same(dirichlet_convolution(f, g), h));
        auto u = dirichlet_inverse(f);
        auto e = dirichlet_convolution(f, u);
        CHECK_EQ(e[1].val(), 1u);
        for (int m = 2; m <= n; m++) CHECK_EQ(e[m].val(), 0u);
        auto z = f;
        divisor_zeta(z);
        CHECK(same(z, zf));
        divisor_mobius(z);
        CHECK(same(z, f));
        auto w = f;
        multiple_zeta(w);
        CHECK(same(w, mf));
        multiple_mobius(w);
        CHECK(same(w, f));
    }
    for (int it = 0; it < test::iters(150); it++) {  // quotient-table versions
        long long n = it < 30 ? it + 1 : test::rand_int(1LL, it % 5 ? 3000LL : 60000LL);
        auto f = rand_fn((int)n), g = rand_fn((int)n);
        QuotientTable<mint> F(n), G(n);
        vector<mint> pf(n + 1, 0), pg(n + 1, 0);
        for (long long i = 1; i <= n; i++) pf[i] = pf[i - 1] + f[i], pg[i] = pg[i - 1] + g[i];
        for (long long v : F.keys()) F[v] = pf[v], G[v] = pg[v];
        auto h = dirichlet_convolution(f, g), u = dirichlet_inverse(f);
        for (long long i = 1; i <= n; i++) h[i] += h[i - 1], u[i] += u[i - 1];
        auto H = dirichlet_convolution_prefix(F, G);
        auto U = dirichlet_inverse_prefix(F);
        for (long long v : F.keys()) {
            CHECK_EQ(H[v].val(), h[v].val());
            CHECK_EQ(U[v].val(), u[v].val());
        }
    }
    test::pass();
}
