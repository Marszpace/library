#include "test-utils.h"
#include "graph/mst.h"

using ll = long long;

int main() {
    for (long long it = 0; it < test::iters(3000); it++) {
        int n = test::rand_int(1, 6), m = test::rand_int(0, 9);
        vector<tuple<int, int, ll>> edges;
        const ll INF = LLONG_MAX;
        vector<vector<ll>> w(n, vector<ll>(n, INF));
        for (int i = 0; i < m; i++) {
            int u = test::rand_int(0, n - 1), v = test::rand_int(0, n - 1);
            ll c = test::rand_int(-5LL, 5LL);
            edges.push_back({u, v, c});
            if (u != v) w[u][v] = w[v][u] = min(w[u][v], c);
        }
        // brute: over all edge subsets, keep forests with the most edges, take the cheapest
        int best_cnt = -1;
        ll best = 0;
        for (int mask = 0; mask < (1 << m); mask++) {
            DSU d(n);
            bool forest = true;
            int cnt = 0;
            ll cost = 0;
            for (int i = 0; i < m && forest; i++) {
                if (!(mask >> i & 1)) continue;
                auto [u, v, c] = edges[i];
                forest = d.unite(u, v);
                cnt++, cost += c;
            }
            if (!forest) continue;
            if (cnt > best_cnt || (cnt == best_cnt && cost < best)) best_cnt = cnt, best = cost;
        }
        auto [cost, ids] = kruskal(n, edges);
        CHECK_EQ(cost, best);
        CHECK_EQ((int)ids.size(), best_cnt);
        DSU d(n);
        ll sum = 0;
        for (int i : ids) {
            auto [u, v, c] = edges[i];
            CHECK(d.unite(u, v));
            sum += c;
        }
        CHECK_EQ(sum, cost);
        auto [cost2, par] = prim_dense(w);
        CHECK_EQ(cost2, best);
        ll psum = 0;
        int roots = 0;
        for (int v = 0; v < n; v++) {
            if (par[v] == -1) roots++;
            else psum += w[v][par[v]];
        }
        CHECK_EQ(psum, best);
        CHECK_EQ(n - roots, best_cnt);
    }
    test::pass();
}
