#include "test-utils.h"
#include "graph/dijkstra.h"

using ll = long long;

int main() {
    for (long long it = 0; it < test::iters(3000); it++) {
        int n = test::rand_int(1, 12), m = test::rand_int(0, 30);
        ll maxw = it % 2 ? 5 : (ll)1e15;
        vector<vector<pair<int, ll>>> g(n);
        vector<vector<ll>> w(n, vector<ll>(n, LLONG_MAX));  // cheapest edge u -> v
        for (int i = 0; i < m; i++) {
            int u = test::rand_int(0, n - 1), v = test::rand_int(0, n - 1);
            ll c = test::rand_int(0LL, maxw);
            g[u].push_back({v, c});
            w[u][v] = min(w[u][v], c);
        }
        int s = test::rand_int(0, n - 1);
        // reference: Bellman-Ford style relaxation (weights are non-negative)
        vector<ll> d(n, LLONG_MAX);
        d[s] = 0;
        for (int r = 0; r < n; r++) {
            for (int u = 0; u < n; u++) {
                for (int v = 0; v < n; v++) {
                    if (d[u] != LLONG_MAX && w[u][v] != LLONG_MAX) d[v] = min(d[v], d[u] + w[u][v]);
                }
            }
        }
        auto sp = dijkstra(g, s);
        CHECK_EQ(sp.dist, d);
        for (int t = 0; t < n; t++) {
            auto p = sp.path(t);
            CHECK_EQ(sp.reachable(t), d[t] != LLONG_MAX);
            if (!sp.reachable(t)) {
                CHECK(p.empty());
                continue;
            }
            CHECK(p.front() == s && p.back() == t);
            ll len = 0;
            for (int i = 0; i + 1 < (int)p.size(); i++) {
                CHECK(w[p[i]][p[i + 1]] != LLONG_MAX);
                len += w[p[i]][p[i + 1]];
            }
            CHECK_EQ(len, d[t]);
        }
    }
    test::pass();
}
