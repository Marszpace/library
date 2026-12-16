#include "test-utils.h"
#include "tree-brute.h"
#include "tree/lca-rmq.h"
#include "tree/path-intersection.h"

int main() {
    for (long long it = 0; it < test::iters(3000); it++) {
        int n = test::rand_int(1, 30), root = test::rand_int(0, n - 1);
        BruteTree bt(n, test::rand_tree(n), root);
        LcaRmq t(bt.adj, root);
        for (int k = 0; k < 20; k++) {
            int a = test::rand_int(0, n - 1), b = test::rand_int(0, n - 1);
            int c = test::rand_int(0, n - 1), d = test::rand_int(0, n - 1);
            auto p1 = bt.path(a, b), p2 = bt.path(c, d);
            set<int> s1(p1.begin(), p1.end()), common;
            for (int x : p2)
                if (s1.count(x)) common.insert(x);
            auto got = path_intersection(t, a, b, c, d);
            CHECK_EQ(got.has_value(), !common.empty());
            if (got) {
                auto px = bt.path(got->first, got->second);
                CHECK_EQ(set<int>(px.begin(), px.end()), common);
            }
            int v = test::rand_int(0, n - 1);
            CHECK_EQ(on_path(t, a, b, v), s1.count(v) == 1);
        }
    }
    test::pass();
}
