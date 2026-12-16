#include "test-utils.h"
#include "ds/sparse-table.h"

int main() {
    for (long long it = 0; it < test::iters(2000); it++) {
        int n = test::rand_int(1, 40);
        auto a = test::rand_vec<long long>(n, it % 2 ? -5 : 1, it % 2 ? 5 : 1000000000000LL);
        SparseTable mn(a, [](long long x, long long y) { return min(x, y); });
        SparseTable mx(a, [](long long x, long long y) { return max(x, y); });
        SparseTable g(a, [](long long x, long long y) { return gcd(x, y); });
        for (int k = 0; k < 40; k++) {
            int l = test::rand_int(0, n - 1), r = test::rand_int(l + 1, n);
            CHECK_EQ(mn.query(l, r), *min_element(a.begin() + l, a.begin() + r));
            CHECK_EQ(mx.query(l, r), *max_element(a.begin() + l, a.begin() + r));
            long long gg = 0;
            for (int i = l; i < r; i++) gg = gcd(gg, a[i]);
            CHECK_EQ(g.query(l, r), gg);
        }
    }
    SparseTable empty(vector<int>{}, [](int x, int y) { return min(x, y); });
    (void)empty;
    test::pass();
}
