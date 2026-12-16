#include "test-utils.h"
#include "graph/steiner-tree.h"
#include "ds/dsu.h"

using ll = long long;

int main() {
    for (long long it = 0; it < test::iters(2000); it++) {
        int n = test::rand_int(1, 7), m = test::rand_int(0, 11);
        vector<tuple<int, int, ll>> edges;
        for (int i = 0; i < m; i++) {
            int u = test::rand_int(0, n - 1), v = test::rand_int(0, n - 1);  // loops, multi-edges
            edges.push_back({u, v, test::rand_int(0LL, it % 3 == 0 ? 2LL : 1000000000LL)});
        }
        int k = test::rand_int(0, n);
        vector<int> term(n);
        iota(term.begin(), term.end(), 0);
        shuffle(term.begin(), term.end(), test::rng());
        term.resize(k);
        // brute: all edge subsets connecting the terminals
        ll best = LLONG_MAX;
        for (int s = 0; s < (1 << m); s++) {
            DSU d(n);
            ll c = 0;
            for (int i = 0; i < m; i++)
                if (s >> i & 1) d.unite(get<0>(edges[i]), get<1>(edges[i])), c += get<2>(edges[i]);
            bool ok = true;
            for (int t : term) ok &= d.same(t, term[0]);
            if (ok) best = min(best, c);
        }
        auto st = steiner_tree(n, edges, term);
        CHECK_EQ(st.has_value(), best != LLONG_MAX);
        if (!st) continue;
        CHECK_EQ(st->cost, best);
        DSU d(n);
        ll c = 0;
        for (size_t i = 0; i < st->edges.size(); i++) {
            int id = st->edges[i];
            CHECK(0 <= id && id < m && (i == 0 || st->edges[i - 1] < id));
            d.unite(get<0>(edges[id]), get<1>(edges[id])), c += get<2>(edges[id]);
        }
        CHECK_EQ(c, best);
        for (int t : term) CHECK(d.same(t, term[0]));
    }
    test::pass();
}
