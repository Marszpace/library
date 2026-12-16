#include "test-utils.h"
#include "math/modint.h"
#include "ds/monoids.h"
#include "ds/disjoint-sparse-table.h"

using mint = Mint<998244353>;
using F = pair<mint, mint>;

int main() {
    for (long long it = 0; it < test::iters(2000); it++) {
        int n = test::rand_int(0, 70);
        vector<F> a(n);
        for (auto& f : a) f = {test::rand_int(0, 100), test::rand_int(0, 100)};
        DisjointSparseTable<MonoidAffine<mint>> dst(a);
        for (int l = 0; l <= n; l++) {
            F acc = MonoidAffine<mint>::e();
            CHECK(dst.query(l, l) == acc);
            for (int r = l + 1; r <= n; r++) {
                acc = MonoidAffine<mint>::op(acc, a[r - 1]);
                CHECK(dst.query(l, r) == acc);
            }
        }
    }
    // non-power-of-two sizes around the level boundaries with sums
    for (int n : {1, 2, 3, 63, 64, 65, 1000}) {
        auto a = test::rand_vec<long long>(n, -1000000000000LL, 1000000000000LL);
        DisjointSparseTable<MonoidSum<long long>> dst(a);
        vector<long long> pre(n + 1, 0);
        for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + a[i];
        for (int k = 0; k < 2000; k++) {
            int l = test::rand_int(0, n), r = test::rand_int(l, n);
            CHECK_EQ(dst.query(l, r), pre[r] - pre[l]);
        }
    }
    test::pass();
}
