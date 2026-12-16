#include "test-utils.h"
#include "tree-brute.h"
#include "tree/contour-query.h"

int main() {
    for (long long it = 0; it < test::iters(1500); it++) {
        int n = test::rand_int(1, 30);
        BruteTree bt(n, test::rand_tree(n), 0);
        auto dist = [&](int u, int v) { return (int)bt.path(u, v).size() - 1; };
        auto a = test::rand_vec<long long>(n, -5, 5);
        ContourQuery<long long> cq(bt.adj, a);     // point add / range sum
        ContourQuery<long long> cr(bt.adj, a);     // range add / point get
        auto b = a;
        for (int k = 0; k < 40; k++) {
            int p = test::rand_int(0, n - 1), l = test::rand_int(-2, n + 1), r = test::rand_int(-2, n + 2);
            long long x = test::rand_int(-5, 5);
            int type = test::rand_int(0, 3);
            if (type == 0) {
                cq.add(p, x), a[p] += x;
            } else if (type == 1) {
                long long expect = 0;
                for (int v = 0; v < n; v++) {
                    int d = dist(p, v);
                    if (l <= d && d < r) expect += a[v];
                }
                CHECK_EQ(cq.sum(p, l, r), expect);
            } else if (type == 2) {
                cr.add_range(p, l, r, x);
                for (int v = 0; v < n; v++) {
                    int d = dist(p, v);
                    if (l <= d && d < r) b[v] += x;
                }
            } else {
                CHECK_EQ(cr.get(p), b[p]);
            }
        }
        for (int v = 0; v < n; v++) CHECK_EQ(cr.get(v), b[v]);
    }
    test::pass();
}
