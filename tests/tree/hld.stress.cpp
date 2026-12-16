#include "test-utils.h"
#include "tree/hld.h"
#include "tree-brute.h"

int main() {
    for (long long it = 0; it < test::iters(2000); it++) {
        int n = test::rand_int(1, 40), root = test::rand_int(0, n - 1);
        auto edges = test::rand_tree(n);
        BruteTree bt(n, edges, root);
        HLD h(bt.adj, root);
        vector<int> seen(n, 0);
        for (int v = 0; v < n; v++) {
            CHECK_EQ(h.vertex_at[h.pos[v]], v);
            seen[h.pos[v]]++;
            CHECK_EQ(h.depth[v], bt.dep[v]);
            CHECK_EQ(h.parent[v], bt.par[v]);
            auto [l, r] = h.subtree(v);
            for (int x = 0; x < n; x++) CHECK_EQ(l <= h.pos[x] && h.pos[x] < r, bt.in_subtree(x, v));
        }
        CHECK(count(seen.begin(), seen.end(), 1) == n);
        for (int k = 0; k < 40; k++) {
            int u = test::rand_int(0, n - 1), v = test::rand_int(0, n - 1);
            auto p = bt.path(u, v);
            CHECK_EQ(h.lca(u, v), bt.lca(u, v));
            CHECK_EQ(h.dist(u, v), (int)p.size() - 1);
            int j = test::rand_int(-1, (int)p.size() + 1);
            CHECK_EQ(h.jump(u, v, j), 0 <= j && j < (int)p.size() ? p[j] : -1);
            // ordered vertex path
            vector<int> walk;
            int ranges = 0;
            for (auto [l, r, up] : h.path(u, v)) {
                CHECK(l < r);
                ranges++;
                if (up) for (int i = r - 1; i >= l; i--) walk.push_back(h.vertex_at[i]);
                else for (int i = l; i < r; i++) walk.push_back(h.vertex_at[i]);
            }
            CHECK_EQ(walk, p);
            CHECK(ranges <= 2 * (32 - __builtin_clz(n)) + 1);
            // edges: path vertices except the LCA (each edge stored at its child)
            vector<int> ew, ex;
            for (auto [l, r, up] : h.path(u, v, true)) {
                CHECK(l < r);
                if (up) for (int i = r - 1; i >= l; i--) ew.push_back(h.vertex_at[i]);
                else for (int i = l; i < r; i++) ew.push_back(h.vertex_at[i]);
            }
            for (int x : p)
                if (x != bt.lca(u, v)) ex.push_back(x);
            CHECK_EQ(ew, ex);
        }
    }
    test::pass();
}
