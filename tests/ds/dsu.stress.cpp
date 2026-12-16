#include "test-utils.h"
#include "ds/dsu.h"

int main() {
    for (long long it = 0; it < test::iters(3000); it++) {
        int n = test::rand_int(1, 30);
        DSU d(n);
        vector<int> label(n);  // naive: relabel on every union
        iota(label.begin(), label.end(), 0);
        int ops = test::rand_int(0, 60);
        for (int k = 0; k < ops; k++) {
            int a = test::rand_int(0, n - 1), b = test::rand_int(0, n - 1);
            if (test::rand_int(0, 1)) {
                bool merged = label[a] != label[b];
                CHECK_EQ(d.unite(a, b), merged);
                int la = label[a], lb = label[b];
                for (int& x : label)
                    if (x == lb) x = la;
            } else {
                CHECK_EQ(d.same(a, b), label[a] == label[b]);
                CHECK_EQ(d.size(a), (int)count(label.begin(), label.end(), label[a]));
            }
            CHECK_EQ(d.count(), (int)set<int>(label.begin(), label.end()).size());
        }
        auto groups = d.groups();
        CHECK_EQ((int)groups.size(), d.count());
        int total = 0;
        for (auto& g : groups) {
            total += (int)g.size();
            for (int x : g) CHECK_EQ(label[x], label[g[0]]);
        }
        CHECK_EQ(total, n);
    }
    // Long chain: path compression must not overflow the stack (union by size bounds depth).
    DSU big(1 << 20);
    for (int i = 1; i < (1 << 20); i++) big.unite(i - 1, i);
    CHECK_EQ(big.size(12345), 1 << 20);
    test::pass();
}
