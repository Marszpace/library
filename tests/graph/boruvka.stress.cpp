#include "test-utils.h"
#include "graph/boruvka.h"
#include "graph/mst.h"

using ll = long long;

int main() {
    for (long long it = 0; it < test::iters(2000); it++) {
        int n = test::rand_int(1, 25);
        ll hi = it % 2 ? 3 : 1000000000;  // small range: many ties
        double p = test::rand_real(0, 1);     // edge density (sparse: disconnected)
        vector<vector<ll>> w(n, vector<ll>(n, -1));
        vector<tuple<int, int, ll>> edges;
        for (int u = 0; u < n; u++)
            for (int v = u + 1; v < n; v++)
                if (test::rand_real(0, 1) < p) {
                    w[u][v] = w[v][u] = test::rand_int(0LL, hi);
                    edges.push_back({u, v, w[u][v]});
                }
        int calls = 0;
        auto oracle = [&](const vector<int>& comp, int k) {
            calls++;
            CHECK(k >= 2);
            vector<pair<ll, int>> res(n, {0, -1});
            for (int u = 0; u < n; u++)
                for (int v = 0; v < n; v++)
                    if (w[u][v] != -1 && comp[u] != comp[v] && (res[u].second == -1 || w[u][v] < res[u].first))
                        res[u] = {w[u][v], v};
            return res;
        };
        auto [cost, tree] = boruvka<ll>(n, oracle);
        auto [ref_cost, ref_ids] = kruskal(n, edges);
        CHECK_EQ(cost, ref_cost);
        CHECK_EQ(tree.size(), ref_ids.size());
        CHECK(calls <= 2 + __lg(n));
        DSU d(n);
        ll sum = 0;
        for (auto [u, v] : tree) CHECK(w[u][v] != -1 && d.unite(u, v)), sum += w[u][v];
        CHECK_EQ(sum, cost);
    }
    test::pass();
}
