#include "test-utils.h"
#include "flow/global-min-cut.h"

using ll = long long;

int main() {
    for (long long it = 0; it < test::iters(3000); it++) {
        int n = test::rand_int(2, 10), m = test::rand_int(0, 25);
        vector<vector<ll>> w(n, vector<ll>(n, 0));
        for (int i = 0; i < m; i++) {
            int u = test::rand_int(0, n - 1), v = test::rand_int(0, n - 1);  // loops, multi-edges
            ll c = test::rand_int(0LL, it % 2 ? 3LL : 1000000000LL);
            w[u][v] += c;
            if (u != v) w[v][u] += c;
        }
        auto cut_of = [&](int mask) {
            ll c = 0;
            for (int u = 0; u < n; u++)
                for (int v = 0; v < n; v++)
                    if ((mask >> u & 1) && !(mask >> v & 1)) c += w[u][v];
            return c;
        };
        ll best = LLONG_MAX;
        for (int mask = 1; mask + 1 < (1 << n); mask++) best = min(best, cut_of(mask));
        auto [cut, side] = global_min_cut(w);
        CHECK_EQ(cut, best);
        CHECK(!side.empty() && (int)side.size() < n);
        int mask = 0;
        for (int v : side) mask |= 1 << v;
        CHECK_EQ(__builtin_popcount(mask), (int)side.size());
        CHECK_EQ(cut_of(mask), best);
    }
    test::pass();
}
