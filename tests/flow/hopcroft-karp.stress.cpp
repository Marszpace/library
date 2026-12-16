#include "test-utils.h"
#include "flow/hopcroft-karp.h"

int main() {
    for (long long it = 0; it < test::iters(5000); it++) {
        int nl = test::rand_int(0, 8), nr = test::rand_int(0, 8);
        HopcroftKarp hk(nl, nr);
        vector<pair<int, int>> es;
        int m = nl && nr ? test::rand_int(0, 20) : 0;
        for (int i = 0; i < m; i++) {
            int l = test::rand_int(0, nl - 1), r = test::rand_int(0, nr - 1);
            hk.add_edge(l, r), es.push_back({l, r});
        }
        // brute: DP over subsets of right vertices
        vector<int> dp(1 << nr, -1);
        dp[0] = 0;
        int best = 0;
        for (int l = 0; l < nl; l++) {
            vector<int> nd = dp;
            for (int mask = 0; mask < (1 << nr); mask++) {
                if (dp[mask] < 0) continue;
                for (auto [a, r] : es)
                    if (a == l && !(mask >> r & 1)) nd[mask | 1 << r] = max(nd[mask | 1 << r], dp[mask] + 1);
            }
            dp = nd;
        }
        for (int x : dp) best = max(best, x);
        int k = hk.max_matching();
        CHECK_EQ(k, best);
        int cnt = 0;
        for (int l = 0; l < nl; l++) {
            int r = hk.match_l[l];
            if (r == -1) continue;
            cnt++;
            CHECK_EQ(hk.match_r[r], l);
            CHECK(find(es.begin(), es.end(), pair{l, r}) != es.end());
        }
        CHECK_EQ(cnt, k);
        auto [cl, cr] = hk.min_vertex_cover();
        CHECK_EQ((int)(cl.size() + cr.size()), k);
        for (auto [l, r] : es) {
            bool covered = binary_search(cl.begin(), cl.end(), l) || binary_search(cr.begin(), cr.end(), r);
            CHECK(covered);
        }
        CHECK_EQ(hk.max_matching(), k);  // idempotent
    }
    test::pass();
}
