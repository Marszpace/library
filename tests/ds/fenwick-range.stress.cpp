#include "test-utils.h"
#include "ds/fenwick-range.h"

int main() {
    for (long long it = 0; it < test::iters(3000); it++) {
        int n = test::rand_int(0, 40);
        auto a = test::rand_vec<long long>(n, -1000000, 1000000);
        RangeFenwick<long long> fw = it % 2 ? RangeFenwick<long long>(a) : RangeFenwick<long long>(n);
        if (it % 2 == 0) {
            for (int i = 0; i < n; i++) fw.add(i, i + 1, a[i]);
        }
        for (int k = 0; k < 60; k++) {
            int l = test::rand_int(0, n), r = test::rand_int(l, n);
            if (test::rand_int(0, 1)) {
                long long v = test::rand_int(-1000000LL, 1000000LL);
                fw.add(l, r, v);
                for (int i = l; i < r; i++) a[i] += v;
            } else {
                CHECK_EQ(fw.sum(l, r), accumulate(a.begin() + l, a.begin() + r, 0LL));
                if (l < n) CHECK_EQ(fw.get(l), a[l]);
            }
        }
    }
    test::pass();
}
