#include "test-utils.h"
#include "flow/gomory-hu.h"
#include "ds/dsu.h"

using ll = long long;

int main() {
    CHECK(gomory_hu<ll>(1, {}).empty());
    for (long long it = 0; it < test::iters(1500); it++) {
        int n = test::rand_int(2, 9), m = test::rand_int(0, 20);
        vector<tuple<int, int, ll>> edges;
        vector<vector<ll>> w(n, vector<ll>(n, 0));
        for (int i = 0; i < m; i++) {
            int u = test::rand_int(0, n - 1), v = test::rand_int(0, n - 1);  // loops, multi-edges
            ll c = test::rand_int(0LL, it % 2 ? 3LL : 1000000000LL);
            edges.push_back({u, v, c});
            if (u != v) w[u][v] += c, w[v][u] += c;
        }
        // brute pairwise min cut over all vertex subsets
        vector<vector<ll>> best(n, vector<ll>(n, LLONG_MAX));
        for (int mask = 1; mask + 1 < (1 << n); mask++) {
            ll c = 0;
            for (int u = 0; u < n; u++)
                for (int v = 0; v < n; v++)
                    if ((mask >> u & 1) && !(mask >> v & 1)) c += w[u][v];
            for (int u = 0; u < n; u++)
                for (int v = 0; v < n; v++)
                    if ((mask >> u & 1) && !(mask >> v & 1)) best[u][v] = best[v][u] = min(best[u][v], c);
        }
        auto tree = gomory_hu(n, edges);
        CHECK_EQ((int)tree.size(), n - 1);
        vector<vector<pair<int, ll>>> adj(n);
        DSU d(n);
        for (auto [u, v, c] : tree) {
            CHECK(d.unite(u, v));
            adj[u].push_back({v, c}), adj[v].push_back({u, c});
        }
        for (int s = 0; s < n; s++) {  // path minimum from s by DFS
            vector<ll> mn(n, -1);
            mn[s] = LLONG_MAX;
            vector<int> stk = {s};
            while (!stk.empty()) {
                int u = stk.back();
                stk.pop_back();
                for (auto [v, c] : adj[u])
                    if (mn[v] == -1) mn[v] = min(mn[u], c), stk.push_back(v);
            }
            for (int t = 0; t < n; t++)
                if (t != s) CHECK_EQ(mn[t], best[s][t]);
        }
    }
    test::pass();
}
