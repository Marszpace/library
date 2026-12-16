#include "test-utils.h"
#include "math/modint.h"
#include "ds/monoids.h"
#include "ds/segtree-merge.h"

using mint = Mint<998244353>;
using F = pair<mint, mint>;
using M = MonoidAffine<mint>;

int main() {
    for (long long it = 0; it < test::iters(1000); it++) {
        int n = test::rand_int(1, 16);
        MergeableSegTree<M> ms(n);
        vector<int> roots;
        vector<vector<F>> arr;  // brute force per tree (e() where empty)
        auto fresh = [&] { roots.push_back(0), arr.push_back(vector<F>(n, M::e())); };
        fresh();
        for (int k = 0; k < 60; k++) {
            int type = test::rand_int(0, 4);
            int i = test::rand_int(0, (int)roots.size() - 1);
            if (type == 0) {
                int p = test::rand_int(0, n - 1);
                F x = {test::rand_int(0, 9), test::rand_int(0, 9)};
                roots[i] = ms.add(roots[i], p, x);
                arr[i][p] = M::op(arr[i][p], x);
            } else if (type == 1 && roots.size() >= 2) {
                int j = test::rand_int(0, (int)roots.size() - 1);
                if (i == j) continue;
                roots[i] = ms.merge(roots[i], roots[j]);
                for (int p = 0; p < n; p++) arr[i][p] = M::op(arr[i][p], arr[j][p]);
                roots.erase(roots.begin() + j), arr.erase(arr.begin() + j);
            } else if (type == 2) {
                int cut = test::rand_int(0, n);
                auto [lo, hi] = ms.split(roots[i], cut);
                vector<F> b(n, M::e());
                for (int p = cut; p < n; p++) b[p] = arr[i][p], arr[i][p] = M::e();
                roots[i] = lo, roots.push_back(hi), arr.push_back(b);
            } else if (type == 3) {
                fresh();
            } else {
                int l = test::rand_int(0, n), r = test::rand_int(l, n);
                F acc = M::e();
                for (int p = l; p < r; p++) acc = M::op(acc, arr[i][p]);
                CHECK(ms.query(roots[i], l, r) == acc);
            }
        }
        for (size_t i = 0; i < roots.size(); i++) {
            F acc = M::e();
            for (int p = 0; p < n; p++) acc = M::op(acc, arr[i][p]);
            CHECK(ms.query(roots[i], 0, n) == acc);
        }
    }
    test::pass();
}
