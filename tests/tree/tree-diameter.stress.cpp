#include "test-utils.h"
#include "tree/tree-diameter.h"

using ll = long long;

int main() {
    for (long long it = 0; it < test::iters(3000); it++) {
        int n = test::rand_int(1, 30);
        auto edges = test::rand_tree(n);
        vector<vector<pair<int, ll>>> g(n);
        map<pair<int, int>, ll> wt;
        for (auto [u, v] : edges) {
            ll w = test::rand_int(0LL, it % 2 ? 3LL : (ll)1e12);
            g[u].push_back({v, w}), g[v].push_back({u, w});
            wt[{u, v}] = wt[{v, u}] = w;
        }
        ll best = 0;
        for (int s = 0; s < n; s++) {
            vector<ll> d(n, -1);
            d[s] = 0;
            vector<int> stk = {s};
            while (!stk.empty()) {
                int u = stk.back();
                stk.pop_back();
                best = max(best, d[u]);
                for (auto [v, w] : g[u])
                    if (d[v] == -1) d[v] = d[u] + w, stk.push_back(v);
            }
        }
        auto [len, path] = tree_diameter(g);
        CHECK_EQ(len, best);
        CHECK(!path.empty());
        ll sum = 0;
        for (int i = 0; i + 1 < (int)path.size(); i++) {
            CHECK(wt.count({path[i], path[i + 1]}));
            sum += wt[{path[i], path[i + 1]}];
        }
        CHECK_EQ(sum, len);
        CHECK_EQ(set<int>(path.begin(), path.end()).size(), path.size());
    }
    test::pass();
}
