#include "test-utils.h"
#include "tree/rerooting.h"
#include "tree-brute.h"

using ll = long long;

int main() {
    for (long long it = 0; it < test::iters(2000); it++) {
        int n = test::rand_int(1, 30);
        auto edges = test::rand_tree(n);
        // directed weights: entry (v, id) in g[u] has id 2e (u < v) or 2e + 1 (u > v)
        vector<ll> w(2 * n);
        for (auto& x : w) x = test::rand_int(0LL, 100LL);
        vector<vector<pair<int, int>>> g(n);
        for (int e = 0; e < n - 1; e++) {
            auto [u, v] = edges[e];
            g[u].push_back({v, u < v ? 2 * e : 2 * e + 1});
            g[v].push_back({u, v < u ? 2 * e : 2 * e + 1});
        }
        // DP: sum over y of the directed distance from the root to y, plus the vertex count
        auto res = rerooting<pair<ll, ll>>(
            g, {0, 0}, [](auto a, auto b) { return pair{a.first + b.first, a.second + b.second}; },
            [&](auto x, int id) { return pair{x.first + x.second * w[id], x.second}; },
            [](auto x, int) { return pair{x.first, x.second + 1}; });
        for (int r = 0; r < n; r++) {
            ll sum = 0;
            vector<ll> dist(n, -1);
            dist[r] = 0;
            vector<int> stk = {r};
            while (!stk.empty()) {
                int u = stk.back();
                stk.pop_back();
                sum += dist[u];
                for (auto [v, id] : g[u])
                    if (dist[v] == -1) dist[v] = dist[u] + w[id], stk.push_back(v);
            }
            CHECK_EQ(res[r], (pair<ll, ll>{sum, n}));
        }
        // a non-sum DP: height of the tree when rooted at r (max over children of 1 + height)
        auto height = rerooting<int>(
            g, -1, [](int a, int b) { return max(a, b); }, [](int x, int) { return x + 1; },
            [](int x, int) { return max(x, 0); });
        BruteTree bt(n, edges, 0);
        for (int r = 0; r < n; r++) {
            int h = 0;
            for (int v = 0; v < n; v++) h = max(h, (int)bt.path(r, v).size() - 1);
            CHECK_EQ(height[r], h);
        }
    }
    CHECK(rerooting<int>(vector<vector<pair<int, int>>>(), 0, plus<int>(), [](int x, int) { return x; },
                         [](int x, int) { return x; })
              .empty());
    test::pass();
}
