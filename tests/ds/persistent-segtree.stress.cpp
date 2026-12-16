#include "test-utils.h"
#include "math/modint.h"
#include "ds/monoids.h"
#include "ds/persistent-segtree.h"

using mint = Mint<998244353>;
using F = pair<mint, mint>;
using M = MonoidAffine<mint>;

int main() {
    for (long long it = 0; it < test::iters(1000); it++) {
        int n = test::rand_int(0, 20);
        vector<F> a(n);
        for (auto& f : a) f = {test::rand_int(0, 9), test::rand_int(0, 9)};
        PersistentSegTree<M> pst(n);
        vector<int> roots = {pst.build(a)};
        vector<vector<F>> arrays = {a};
        for (int k = 0; k < 60; k++) {
            int v = test::rand_int(0, (int)roots.size() - 1);
            if (test::rand_int(0, 1) && n > 0) {
                int p = test::rand_int(0, n - 1);
                F x = {test::rand_int(0, 9), test::rand_int(0, 9)};
                roots.push_back(pst.set(roots[v], p, x));
                arrays.push_back(arrays[v]);
                arrays.back()[p] = x;
            } else {
                int l = test::rand_int(0, n), r = test::rand_int(l, n);
                F acc = M::e();
                for (int i = l; i < r; i++) acc = M::op(acc, arrays[v][i]);
                CHECK(pst.query(roots[v], l, r) == acc);
                if (n > 0) {
                    int p = test::rand_int(0, n - 1);
                    CHECK(pst.get(roots[v], p) == arrays[v][p]);
                }
            }
        }
    }
    // k-th smallest in a range through prefix count versions
    for (long long it = 0; it < test::iters(500); it++) {
        int n = test::rand_int(1, 30), maxv = test::rand_int(1, 10);
        auto a = test::rand_vec(n, 0, maxv - 1);
        PersistentSegTree<MonoidSum<int>> pst(maxv);
        vector<int> roots = {pst.build(vector<int>(maxv, 0))};
        for (int i = 0; i < n; i++) roots.push_back(pst.set(roots[i], a[i], pst.get(roots[i], a[i]) + 1));
        for (int k = 0; k < 30; k++) {
            int l = test::rand_int(0, n), r = test::rand_int(l, n);
            vector<int> sub(a.begin() + l, a.begin() + r);
            sort(sub.begin(), sub.end());
            int j = test::rand_int(0, r - l);
            CHECK_EQ(pst.kth(roots[l], roots[r], j), j < r - l ? sub[j] : maxv);
        }
    }
    test::pass();
}
