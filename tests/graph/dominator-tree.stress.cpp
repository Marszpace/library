#include "test-utils.h"
#include "graph/dominator-tree.h"

// Brute: u dominates v iff v is unreachable from root once u is removed.
int main() {
    for (long long it = 0; it < test::iters(3000); it++) {
        int n = test::rand_int(1, 9), m = test::rand_int(0, 20), root = test::rand_int(0, n - 1);
        vector<vector<int>> g(n);
        for (int i = 0; i < m; i++) g[test::rand_int(0, n - 1)].push_back(test::rand_int(0, n - 1));
        auto reach = [&](int banned) {
            vector<char> seen(n, false);
            if (banned == root) return seen;
            vector<int> st = {root};
            seen[root] = true;
            while (!st.empty()) {
                int x = st.back();
                st.pop_back();
                for (int y : g[x])
                    if (y != banned && !seen[y]) seen[y] = true, st.push_back(y);
            }
            return seen;
        };
        auto all = reach(-1);
        vector<vector<char>> without(n);
        for (int u = 0; u < n; u++) without[u] = reach(u);
        auto idom = dominator_tree(g, root);
        for (int v = 0; v < n; v++) {
            if (!all[v]) {
                CHECK_EQ(idom[v], -1);
                continue;
            }
            if (v == root) {
                CHECK_EQ(idom[v], root);
                continue;
            }
            // strict dominators of v; idom = the one dominated by all the others
            vector<int> doms;
            for (int u = 0; u < n; u++)
                if (u != v && !without[u][v]) doms.push_back(u);
            int expect = -1;
            for (int u : doms) {
                bool lowest = true;
                for (int x : doms)
                    if (x != u && without[x][u]) lowest = false;  // x must dominate u
                if (lowest) expect = u;
            }
            CHECK_EQ(idom[v], expect);
        }
    }
    test::pass();
}
