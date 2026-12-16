#include "test-utils.h"
#include "geometry/manhattan-mst.h"

using ll = long long;
using P = Point<ll>;

int main() {
    CHECK_EQ(manhattan_mst({}).first, 0LL);
    CHECK(manhattan_mst({P(5, 5)}).second.empty());
    for (long long it = 0; it < test::iters(3000); it++) {
        int n = test::rand_int(1, 40);
        ll c = it % 3 == 0 ? 4 : (it % 3 == 1 ? 1000 : 1000000000);  // small: duplicates, ties
        vector<P> ps(n);
        for (auto& p : ps) p = P(test::rand_int(-c, c), test::rand_int(-c, c));
        auto dist = [&](int i, int j) { return llabs(ps[i].x - ps[j].x) + llabs(ps[i].y - ps[j].y); };
        // brute: Prim O(n^2)
        vector<ll> best(n, LLONG_MAX);
        vector<char> in(n, 0);
        best[0] = 0;
        ll ref = 0;
        for (int step = 0; step < n; step++) {
            int u = -1;
            for (int v = 0; v < n; v++)
                if (!in[v] && (u == -1 || best[v] < best[u])) u = v;
            in[u] = 1, ref += best[u];
            for (int v = 0; v < n; v++) best[v] = min(best[v], dist(u, v));
        }
        auto [cost, tree] = manhattan_mst(ps);
        CHECK_EQ(cost, ref);
        CHECK_EQ((int)tree.size(), n - 1);
        DSU d(n);
        ll sum = 0;
        for (auto [i, j] : tree) CHECK(d.unite(i, j)), sum += dist(i, j);
        CHECK_EQ(sum, ref);
        CHECK((int)manhattan_mst_candidates(ps).size() <= 4 * n);
    }
    test::pass();
}
