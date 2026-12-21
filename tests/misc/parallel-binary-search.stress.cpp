#include "test-utils.h"
#include "misc/parallel-binary-search.h"

using ll = long long;

struct SimpleDSU {
    vector<int> p;
    SimpleDSU(int n = 0) : p(n) { iota(p.begin(), p.end(), 0); }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
    void unite(int a, int b) { p[find(a)] = find(b); }
    bool same(int a, int b) { return find(a) == find(b); }
};

int main() {
    // first moment two vertices become connected
    for (ll it = 0; it < test::iters(2000); it++) {
        int n = test::rand_int(1, 12), t = test::rand_int(0, 25), q = test::rand_int(0, 25);
        vector<int> eu(t), ev(t), qa(q), qb(q);
        for (int k = 0; k < t; k++) eu[k] = test::rand_int(0, n - 1), ev[k] = test::rand_int(0, n - 1);
        for (int i = 0; i < q; i++) qa[i] = test::rand_int(0, n - 1), qb[i] = test::rand_int(0, n - 1);
        SimpleDSU dsu;
        ll applies = 0, rounds = 0;
        auto ans = parallel_binary_search(
            q, t, [&] { dsu = SimpleDSU(n), rounds++; }, [&](int k) { dsu.unite(eu[k], ev[k]), applies++; },
            [&](int i) { return dsu.same(qa[i], qb[i]); });
        for (int i = 0; i < q; i++) {
            SimpleDSU b(n);
            int want = t + 1;
            for (int k = 0; k <= t; k++) {
                if (b.same(qa[i], qb[i])) {
                    want = k;
                    break;
                }
                if (k < t) b.unite(eu[k], ev[k]);
            }
            CHECK_EQ(ans[i], want);
        }
        CHECK(rounds <= 32 - __builtin_clz(t + 2));
        CHECK(applies <= rounds * t);
    }
    // threshold queries over a long update list
    int t = 100000, q = 50000;
    vector<int> thr(q);
    for (auto& x : thr) x = test::rand_int(0, t + 1);
    int applied = 0;
    auto ans = parallel_binary_search(
        q, t, [&] { applied = 0; }, [&](int) { applied++; }, [&](int i) { return applied >= thr[i]; });
    for (int i = 0; i < q; i++) CHECK_EQ(ans[i], thr[i]);
    test::pass();
}
