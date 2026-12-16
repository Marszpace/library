#include "test-utils.h"
#include "graph/directed-mst.h"

using ll = long long;

int main() {
    for (long long it = 0; it < test::iters(3000); it++) {
        int n = test::rand_int(1, 6), m = test::rand_int(0, 10), root = test::rand_int(0, n - 1);
        vector<tuple<int, int, ll>> edges(m);
        for (auto& [u, v, w] : edges) u = test::rand_int(0, n - 1), v = test::rand_int(0, n - 1), w = test::rand_int(-5, 9);
        // Brute: pick one incoming edge per non-root vertex, check reachability.
        optional<ll> best;
        vector<int> pick(n, -1);
        auto rec = [&](auto&& self, int v) -> void {
            if (v == n) {
                vector<vector<int>> ch(n);
                ll cost = 0;
                for (int x = 0; x < n; x++)
                    if (x != root) ch[get<0>(edges[pick[x]])].push_back(x), cost += get<2>(edges[pick[x]]);
                vector<char> seen(n, false);
                vector<int> st = {root};
                seen[root] = true;
                int cnt = 1;
                while (!st.empty()) {
                    int x = st.back();
                    st.pop_back();
                    for (int y : ch[x])
                        if (!seen[y]) seen[y] = true, cnt++, st.push_back(y);
                }
                if (cnt == n && (!best || cost < *best)) best = cost;
                return;
            }
            if (v == root) return self(self, v + 1);
            for (int i = 0; i < m; i++)
                if (get<1>(edges[i]) == v) pick[v] = i, self(self, v + 1);
        };
        rec(rec, 0);
        auto r = directed_mst<ll>(n, edges, root);
        CHECK_EQ(r.has_value(), best.has_value());
        if (!r) continue;
        CHECK_EQ(r->cost, *best);
        // The returned edges form an arborescence of that cost.
        ll cost = 0;
        for (int v = 0; v < n; v++) {
            if (v == root) {
                CHECK_EQ(r->parent[v], -1);
                continue;
            }
            int e = r->edge[v];
            CHECK(0 <= e && e < m && get<1>(edges[e]) == v && get<0>(edges[e]) == r->parent[v]);
            cost += get<2>(edges[e]);
        }
        CHECK_EQ(cost, *best);
        for (int v = 0; v < n; v++) {  // every vertex reaches the root by parents
            int x = v, steps = 0;
            while (x != root && steps <= n) x = r->parent[x], steps++;
            CHECK_EQ(x, root);
        }
    }
    test::pass();
}
