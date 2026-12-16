#include "test-utils.h"
#include "graph/bellman-ford.h"
#include "shortest-path-brute.h"

int main() {
    using ll = long long;
    for (long long it = 0; it < test::iters(3000); it++) {
        int n = test::rand_int(1, 7), m = test::rand_int(0, 12);
        vector<tuple<int, int, ll>> edges;
        for (int i = 0; i < m; i++) {
            edges.push_back({test::rand_int(0, n - 1), test::rand_int(0, n - 1), test::rand_int(-3LL, 10LL)});
        }
        auto ref = brute::all_pairs(n, edges);
        int s = test::rand_int(0, n - 1);
        auto bf = bellman_ford(n, edges, s);
        CHECK_EQ(bf.dist, ref[s]);
        for (int t = 0; t < n; t++) {
            auto p = bf.path(t);
            if (ref[s][t] == brute::INF || ref[s][t] == brute::NEG_INF) {
                CHECK(p.empty());
                continue;
            }
            CHECK(p.front() == s && p.back() == t);
            ll len = 0;
            for (int i = 0; i + 1 < (int)p.size(); i++) {
                ll best = brute::INF;
                for (auto& [u, v, w] : edges)
                    if (u == p[i] && v == p[i + 1]) best = min(best, w);
                CHECK(best != brute::INF);
                len += best;
            }
            CHECK_EQ(len, ref[s][t]);
        }
        // negative cycle anywhere
        bool any_neg = false;
        for (int c = 0; c < n; c++) any_neg |= ref[c][c] == brute::NEG_INF;
        auto cyc = find_negative_cycle(n, edges);
        CHECK_EQ(!cyc.empty(), any_neg);
        if (!cyc.empty()) {
            set<int> distinct(cyc.begin(), cyc.end());
            CHECK_EQ(distinct.size(), cyc.size());
            ll total = 0;
            for (int i = 0; i < (int)cyc.size(); i++) {
                int u = cyc[i], v = cyc[(i + 1) % cyc.size()];
                ll best = brute::INF;
                for (auto& [a, b, w] : edges)
                    if (a == u && b == v) best = min(best, w);
                CHECK(best != brute::INF);
                total += best;
            }
            CHECK(total < 0);
        }
    }
    test::pass();
}
