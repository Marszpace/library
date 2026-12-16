#include "test-utils.h"
#include "tree-brute.h"
#include "tree/virtual-tree.h"

int main() {
    for (long long it = 0; it < test::iters(2000); it++) {
        int n = test::rand_int(1, 40), root = test::rand_int(0, n - 1);
        BruteTree bt(n, test::rand_tree(n), root);
        LcaRmq t(bt.adj, root);
        int k = test::rand_int(1, min(n, 8) + 2);
        vector<int> s(k);
        for (auto& v : s) v = test::rand_int(0, n - 1);
        VirtualTree vt = virtual_tree(t, s);
        set<int> expect;
        for (int u : s)
            for (int v : s) expect.insert(bt.lca(u, v));
        CHECK_EQ(set<int>(vt.vertices.begin(), vt.vertices.end()), expect);
        CHECK_EQ(vt.vertices.size(), expect.size());
        CHECK(vt.vertices.size() <= 2 * set<int>(s.begin(), s.end()).size() - 1);
        int all = s[0];
        for (int v : s) all = bt.lca(all, v);
        CHECK_EQ(vt.vertices[0], all);
        CHECK_EQ(vt.parent[0], -1);
        for (int i = 0; i + 1 < (int)vt.vertices.size(); i++) CHECK(t.tin[vt.vertices[i]] < t.tin[vt.vertices[i + 1]]);
        for (int i = 1; i < (int)vt.vertices.size(); i++) {
            int up = bt.par[vt.vertices[i]];  // nearest proper ancestor inside the set
            while (!expect.count(up)) up = bt.par[up];
            CHECK_EQ(vt.parent[i], up);
        }
    }
    test::pass();
}
