#include "test-utils.h"
#include "flow/kuhn.h"
#include "flow/hopcroft-karp.h"
#include "flow-brute.h"

int main() {
    for (long long it = 0; it < test::iters(3000); it++) {
        int nl = test::rand_int(0, 8), nr = test::rand_int(0, 8);
        int m = nl && nr ? test::rand_int(0, 25) : 0;
        Kuhn km(nl, nr);
        HopcroftKarp hk(nl, nr);
        int n = nl + nr + 2, s = n - 2, t = n - 1;
        vector<vector<long long>> cap(n, vector<long long>(n, 0));
        set<pair<int, int>> edges;
        for (int i = 0; i < m; i++) {
            int l = test::rand_int(0, nl - 1), r = test::rand_int(0, nr - 1);  // duplicates allowed
            km.add_edge(l, r), hk.add_edge(l, r), edges.insert({l, r});
            cap[l][nl + r] = 1;
        }
        for (int l = 0; l < nl; l++) cap[s][l] = 1;
        for (int r = 0; r < nr; r++) cap[nl + r][t] = 1;
        int best = (int)brute::max_flow(cap, s, t);
        // incremental: augment a random subset first, then finish
        int got = 0;
        for (int l = 0; l < nl; l++)
            if (test::rand_int(0, 1)) got += km.augment(l);
        CHECK(got <= best);
        CHECK_EQ(km.max_matching(), best);
        CHECK_EQ(hk.max_matching(), best);
        for (int l = 0; l < nl; l++) {
            int r = km.match_l[l];
            if (r != -1) CHECK(edges.count({l, r}) && km.match_r[r] == l);
        }
        for (auto* cover : {new pair<vector<int>, vector<int>>(km.min_vertex_cover()),
                            new pair<vector<int>, vector<int>>(hk.min_vertex_cover())}) {
            auto& [cl, cr] = *cover;
            CHECK_EQ((int)(cl.size() + cr.size()), best);
            for (auto [l, r] : edges)
                CHECK(binary_search(cl.begin(), cl.end(), l) || binary_search(cr.begin(), cr.end(), r));
            delete cover;
        }
    }
    test::pass();
}
