#include "test-utils.h"
#include "graph/floyd-warshall.h"
#include "shortest-path-brute.h"

int main() {
    using ll = long long;
    for (long long it = 0; it < test::iters(3000); it++) {
        int n = test::rand_int(0, 7), m = n ? test::rand_int(0, 12) : 0;
        vector<tuple<int, int, ll>> edges;
        vector<vector<ll>> d(n, vector<ll>(n, LLONG_MAX));
        for (int i = 0; i < n; i++) d[i][i] = 0;
        for (int i = 0; i < m; i++) {
            int u = test::rand_int(0, n - 1), v = test::rand_int(0, n - 1);
            ll w = test::rand_int(-3LL, 10LL);
            edges.push_back({u, v, w});
            d[u][v] = min(d[u][v], w);
        }
        auto ref = brute::all_pairs(n, edges);
        bool any_neg = false;
        for (int c = 0; c < n; c++) any_neg |= ref[c][c] == brute::NEG_INF;
        CHECK_EQ(floyd_warshall(d), any_neg);
        CHECK_EQ(d, ref);
    }
    // Overflow guard: a strongly negative cycle on many vertices.
    int n = 60;
    vector<vector<ll>> d(n, vector<ll>(n, LLONG_MAX));
    for (int i = 0; i < n; i++) d[i][i] = 0, d[i][(i + 1) % n] = -(ll)1e17;
    CHECK(floyd_warshall(d));
    for (auto& row : d)
        for (ll x : row) CHECK_EQ(x, LLONG_MIN);
    test::pass();
}
