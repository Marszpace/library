#include "test-utils.h"
#include "graph/min-mean-cycle.h"

using ll = long long;

int main() {
    for (long long it = 0; it < test::iters(3000); it++) {
        int n = test::rand_int(1, 6), m = test::rand_int(0, 10);
        vector<tuple<int, int, ll>> edges(m);
        for (auto& [u, v, w] : edges) u = test::rand_int(0, n - 1), v = test::rand_int(0, n - 1), w = test::rand_int(-9, 9);
        // Brute: all simple cycles (each starting at its smallest vertex), by DFS over edges.
        optional<pair<ll, int>> best;
        vector<char> on(n, false);
        auto dfs = [&](auto&& self, int start, int v, ll sum, int len) -> void {
            for (auto& [a, b, w] : edges) {
                if (a != v) continue;
                if (b == start) {
                    ll s = sum + w;
                    int l = len + 1;
                    if (!best || s * best->second < best->first * l) best = pair<ll, int>{s, l};
                } else if (b > start && !on[b]) {
                    on[b] = true;
                    self(self, start, b, sum + w, len + 1);
                    on[b] = false;
                }
            }
        };
        for (int s = 0; s < n; s++) on[s] = true, dfs(dfs, s, s, 0, 0), on[s] = false;
        auto c = min_mean_cycle<ll>(n, edges);
        CHECK_EQ(c.has_value(), best.has_value());
        if (!c) continue;
        CHECK(c->den > 0);
        CHECK_EQ(c->num * best->second, best->first * c->den);
        // The returned cycle is closed and has exactly this mean.
        ll sum = 0;
        int len = (int)c->edges.size();
        for (int i = 0; i < len; i++) {
            auto [a, b, w] = edges[c->edges[i]];
            CHECK_EQ(b, get<0>(edges[c->edges[(i + 1) % len]]));
            sum += w;
        }
        CHECK_EQ(sum * c->den, c->num * len);
    }
    test::pass();
}
