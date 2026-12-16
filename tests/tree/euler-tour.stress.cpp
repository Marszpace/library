#include "test-utils.h"
#include "tree-brute.h"
#include "tree/euler-tour.h"

int main() {
    for (long long it = 0; it < test::iters(2000); it++) {
        int n = test::rand_int(1, 40), root = test::rand_int(0, n - 1);
        auto edges = test::rand_tree(n);
        BruteTree bt(n, edges, root);
        EulerTour et(bt.adj, root);
        vector<int> seen(n, 0);
        for (int v = 0; v < n; v++) {
            CHECK_EQ(et.order[et.tin[v]], v);
            CHECK_EQ(et.parent[v], bt.par[v]);
            CHECK_EQ(et.depth[v], bt.dep[v]);
            seen[et.tin[v]]++;
            for (int u = 0; u < n; u++) {
                bool in = bt.in_subtree(u, v);
                CHECK_EQ(et.tin[v] <= et.tin[u] && et.tin[u] < et.tout[v], in);
                CHECK_EQ(et.is_ancestor(v, u), in);
            }
        }
        CHECK_EQ(seen, vector<int>(n, 1));
        CHECK_EQ(et.tin[root], 0);
        CHECK_EQ(et.tout[root], n);
        // Root-path sums via +x at tin, -x at tout.
        auto val = test::rand_vec(n, -5, 5);
        vector<int> diff(n + 1, 0);
        for (int v = 0; v < n; v++) diff[et.tin[v]] += val[v], diff[et.tout[v]] -= val[v];
        for (int v = 0; v < n; v++) {
            int pre = 0, expect = 0;
            for (int i = 0; i <= et.tin[v]; i++) pre += diff[i];
            for (int x = v; x != -1; x = bt.par[x]) expect += val[x];
            CHECK_EQ(pre, expect);
        }
    }
    test::pass();
}
