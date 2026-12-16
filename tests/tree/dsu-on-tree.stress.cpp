#include "test-utils.h"
#include "tree-brute.h"
#include "tree/dsu-on-tree.h"

int main() {
    for (long long it = 0; it < test::iters(2000); it++) {
        int n = test::rand_int(1, 50), root = test::rand_int(0, n - 1);
        BruteTree bt(n, test::rand_tree(n), root);
        auto color = test::rand_vec(n, 0, 4);
        vector<int> cnt(5, 0), ans(n, -1), called(n, 0);
        set<int> inside;
        int distinct = 0;
        dsu_on_tree(
            bt.adj, root,
            [&](int v) {
                CHECK(inside.insert(v).second);
                distinct += cnt[color[v]]++ == 0;
            },
            [&](int v) {
                CHECK(inside.erase(v) == 1);
                distinct -= --cnt[color[v]] == 0;
            },
            [&](int v) {
                called[v]++;
                for (int u = 0; u < n; u++) CHECK_EQ(inside.count(u) == 1, bt.in_subtree(u, v));
                ans[v] = distinct;
            });
        CHECK(inside.empty());
        CHECK_EQ(called, vector<int>(n, 1));
        for (int v = 0; v < n; v++) {
            set<int> cs;
            for (int u = 0; u < n; u++)
                if (bt.in_subtree(u, v)) cs.insert(color[u]);
            CHECK_EQ(ans[v], (int)cs.size());
        }
    }
    test::pass();
}
