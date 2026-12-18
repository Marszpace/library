#include "test-utils.h"
#include "flow/min-vertex-cover.h"
#include "flow/hopcroft-karp.h"

int main() {
    for (long long it = 0; it < test::iters(3000); it++) {
        int nl = test::rand_int(0, 9), nr = test::rand_int(0, 9);
        int m = nl && nr ? test::rand_int(0, 30) : 0;
        vector<vector<int>> adj(nl);
        HopcroftKarp hk(nl, nr);
        for (int i = 0; i < m; i++) {
            int l = test::rand_int(0, nl - 1), r = test::rand_int(0, nr - 1);
            adj[l].push_back(r), hk.add_edge(l, r);
        }
        int k = hk.max_matching();
        // brute: smallest vertex set covering every edge
        int best = INT_MAX;
        for (int mask = 0; mask < (1 << (nl + nr)); mask++) {
            bool ok = true;
            for (int l = 0; l < nl && ok; l++)
                for (int r : adj[l]) ok &= (mask >> l & 1) || (mask >> (nl + r) & 1);
            if (ok) best = min(best, __builtin_popcount(mask));
        }
        CHECK_EQ(k, best);  // König
        auto [cl, cr] = konig_vertex_cover(adj, nr, hk.match_l);
        CHECK_EQ((int)(cl.size() + cr.size()), best);
        CHECK(is_sorted(cl.begin(), cl.end()) && is_sorted(cr.begin(), cr.end()));
        for (int l = 0; l < nl; l++)
            for (int r : adj[l])
                CHECK(binary_search(cl.begin(), cl.end(), l) || binary_search(cr.begin(), cr.end(), r));
    }
    test::pass();
}
