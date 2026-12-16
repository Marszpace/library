#include "test-utils.h"
#include "ds/dsu.h"
#include "tree/kruskal-reconstruction-tree.h"

int main() {
    for (long long it = 0; it < test::iters(2000); it++) {
        int n = test::rand_int(1, 12), m = test::rand_int(0, 20);
        vector<tuple<int, int, int>> edges;
        for (auto [u, v] : test::rand_graph(n, min(m, n * (n - 1) / 2)))
            edges.push_back({u, v, test::rand_int(0, 6)});
        KruskalTree<int> kt(n, edges);
        // Structure: binary internal nodes, weights non-decreasing upwards, one root per component.
        DSU comps(n);
        for (auto& [u, v, w] : edges) comps.unite(u, v);
        CHECK_EQ((int)kt.roots.size(), comps.count());
        CHECK_EQ(kt.size, n + (n - comps.count()));
        for (int x = n; x < kt.size; x++)
            for (int c : kt.child[x]) {
                CHECK(c != -1 && kt.parent[c] == x);
                CHECK(c < n || kt.weight[c] <= kt.weight[x]);
            }
        auto ancestors = [&](int x) {
            vector<int> a;
            for (; x != -1; x = kt.parent[x]) a.push_back(x);
            return a;
        };
        for (int u = 0; u < n; u++)
            for (int v = 0; v < n; v++) {
                // Brute bottleneck: the smallest w with u, v connected by edges <= w.
                int best = -1;
                for (int w = 0; w <= 6 && best == -1; w++) {
                    DSU d(n);
                    for (auto& [a, b, c] : edges)
                        if (c <= w) d.unite(a, b);
                    if (d.same(u, v)) best = w;
                }
                if (u == v || !comps.same(u, v)) continue;
                auto au = ancestors(u), av = ancestors(v);
                set<int> su(au.begin(), au.end());
                int l = -1;
                for (int x : av)
                    if (su.count(x)) {
                        l = x;
                        break;
                    }
                CHECK_EQ(kt.weight[l], best);
            }
        // Reachability: leaves under the highest ancestor of v with weight <= w.
        int v = test::rand_int(0, n - 1), w = test::rand_int(0, 6);
        int top = v;
        while (kt.parent[top] != -1 && kt.weight[kt.parent[top]] <= w) top = kt.parent[top];
        DSU d(n);
        for (auto& [a, b, c] : edges)
            if (c <= w) d.unite(a, b);
        int leaves = 0;
        for (int u = 0; u < n; u++) {
            auto au = ancestors(u);
            leaves += find(au.begin(), au.end(), top) != au.end();
        }
        CHECK_EQ(leaves, d.size(v));
        CHECK_EQ((int)kt.adjacency().size(), kt.size);
    }
    test::pass();
}
