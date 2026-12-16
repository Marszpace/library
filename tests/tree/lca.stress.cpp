#include "test-utils.h"
#include "tree/lca.h"
#include "tree-brute.h"

int main() {
    for (long long it = 0; it < test::iters(2000); it++) {
        int n = test::rand_int(1, 40), root = test::rand_int(0, n - 1);
        auto edges = test::rand_tree(n);
        BruteTree bt(n, edges, root);
        LCA t(bt.adj, root);
        for (int v = 0; v < n; v++) {
            CHECK_EQ(t.depth[v], bt.dep[v]);
            CHECK_EQ(t.parent(v), bt.par[v]);
        }
        for (int k = 0; k < 50; k++) {
            int u = test::rand_int(0, n - 1), v = test::rand_int(0, n - 1);
            CHECK_EQ(t.lca(u, v), bt.lca(u, v));
            auto p = bt.path(u, v);
            CHECK_EQ(t.dist(u, v), (int)p.size() - 1);
            int j = test::rand_int(-1, (int)p.size() + 1);
            CHECK_EQ(t.jump(u, v, j), 0 <= j && j < (int)p.size() ? p[j] : -1);
            int kk = test::rand_int(-1, n);
            int x = u;
            for (int s = 0; s < kk && x != -1; s++) x = bt.par[x];
            CHECK_EQ(t.kth_ancestor(u, kk), kk < 0 ? -1 : x);
        }
    }
    test::pass();
}
