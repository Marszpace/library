#include "test-utils.h"
#include "ds/fenwick-tree.h"

int main() {
    for (long long it = 0; it < test::iters(3000); it++) {
        int n = test::rand_int(0, 40);
        bool nonneg = it % 2 == 0;
        auto a = test::rand_vec<long long>(n, nonneg ? 0 : -1000000, 1000000);
        FenwickTree<long long> fw = it % 4 < 2 ? FenwickTree<long long>(a) : FenwickTree<long long>(n);
        if (it % 4 >= 2)
            for (int i = 0; i < n; i++) fw.add(i, a[i]);
        for (int k = 0; k < 60; k++) {
            int type = test::rand_int(0, 3);
            if (type == 0 && n > 0) {
                int i = test::rand_int(0, n - 1);
                long long v = test::rand_int(nonneg ? 0LL : -1000000LL, 1000000LL);
                fw.add(i, v), a[i] += v;
            } else if (type == 1) {
                int l = test::rand_int(0, n), r = test::rand_int(l, n);
                CHECK_EQ(fw.sum(l, r), accumulate(a.begin() + l, a.begin() + r, 0LL));
                CHECK_EQ(fw.prefix(r), accumulate(a.begin(), a.begin() + r, 0LL));
            } else if (type == 2 && n > 0) {
                int i = test::rand_int(0, n - 1);
                CHECK_EQ(fw.get(i), a[i]);
            } else if (nonneg) {
                long long total = accumulate(a.begin(), a.end(), 0LL);
                long long x = test::rand_int(-2LL, total + 2);
                int expect = 0;
                long long s = 0;
                while (expect < n && s + a[expect] < x) s += a[expect++];
                CHECK_EQ(fw.lower_bound(x), expect);
            }
        }
    }
    test::pass();
}
