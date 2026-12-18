#include "test-utils.h"
#include "flow/binary-optimization.h"

using ll = long long;

// f(x, y, z) indexed (x << 2) | (y << 1) | z is submodular if every 2-variable restriction is
bool submodular3(const array<ll, 8>& f) {
    for (int a = 0; a < 3; a++)
        for (int b = a + 1; b < 3; b++) {
            int c = 3 - a - b;
            for (int zc = 0; zc < 2; zc++) {
                auto at = [&](int xa, int xb) {
                    int idx = 0;
                    idx |= xa << (2 - a), idx |= xb << (2 - b), idx |= zc << (2 - c);
                    return f[idx];
                };
                if (at(0, 0) + at(1, 1) > at(0, 1) + at(1, 0)) return false;
            }
        }
    return true;
}

int main() {
    for (long long it = 0; it < test::iters(2000); it++) {
        int n = test::rand_int(1, 7);
        ll c = it % 2 ? 4 : 1000000;
        BinaryOptimization<ll> bo(n);
        vector<function<ll(const vector<int>&)>> terms;
        ll konst = test::rand_int(-c, c);
        bo.add_constant(konst);
        terms.push_back([=](const vector<int>&) { return konst; });
        for (int q = test::rand_int(0, 8); q--;) {
            int kind = test::rand_int(0, n >= 3 ? 2 : n - 1);
            if (kind == 0) {
                int i = test::rand_int(0, n - 1);
                ll c0 = test::rand_int(-c, c), c1 = test::rand_int(-c, c);
                bo.add_unary(i, c0, c1);
                terms.push_back([=](const vector<int>& x) { return x[i] ? c1 : c0; });
            } else if (kind == 1) {
                int i = test::rand_int(0, n - 1), j = (i + 1 + test::rand_int(0, n - 2)) % n;
                ll c00 = test::rand_int(-c, c), c11 = test::rand_int(-c, c), c01 = test::rand_int(-c, c);
                ll c10 = c00 + c11 - c01 + test::rand_int(0LL, c);  // submodular
                bo.add_pairwise(i, j, c00, c01, c10, c11);
                array<ll, 4> tab = {c00, c01, c10, c11};
                terms.push_back([=](const vector<int>& x) { return tab[x[i] * 2 + x[j]]; });
            } else {
                vector<int> p(n);
                iota(p.begin(), p.end(), 0);
                shuffle(p.begin(), p.end(), test::rng());
                int i = p[0], j = p[1], k = p[2];
                array<ll, 8> f;
                do
                    for (auto& v : f) v = test::rand_int(-4, 4) * (c / 4);
                while (!submodular3(f));
                bo.add_ternary(i, j, k, f);
                terms.push_back([=](const vector<int>& x) { return f[x[i] * 4 + x[j] * 2 + x[k]]; });
            }
        }
        auto eval = [&](const vector<int>& x) {
            ll s = 0;
            for (auto& t : terms) s += t(x);
            return s;
        };
        ll best = LLONG_MAX;
        for (int mask = 0; mask < (1 << n); mask++) {
            vector<int> x(n);
            for (int v = 0; v < n; v++) x[v] = mask >> v & 1;
            best = min(best, eval(x));
        }
        auto [cost, x] = bo.solve();
        CHECK_EQ(cost, best);
        CHECK_EQ((int)x.size(), n);
        CHECK_EQ(eval(x), best);
    }
    test::pass();
}
