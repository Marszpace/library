#include "test-utils.h"
#include "math/modint.h"
#include "ds/monoids.h"
#include "ds/dynamic-segtree.h"

using mint = Mint<998244353>;
using F = pair<mint, mint>;
using M = MonoidAffine<mint>;

int main() {
    for (long long it = 0; it < test::iters(1000); it++) {
        long long n = it % 3 == 0 ? test::rand_int(1LL, 20LL) : test::rand_int(1LL, (long long)4e18);
        // a few hot positions so updates collide, including the ends
        vector<long long> hot = {0, n - 1};
        for (int i = 0; i < 6; i++) hot.push_back(test::rand_int(0LL, n - 1));
        DynamicSegTree<M> st(n);
        map<long long, F> a;
        for (int k = 0; k < 60; k++) {
            if (test::rand_int(0, 1)) {
                long long p = hot[test::rand_int(0, (int)hot.size() - 1)];
                F x = {test::rand_int(0, 9), test::rand_int(0, 9)};
                st.set(p, x), a[p] = x;
            } else {
                long long l = hot[test::rand_int(0, (int)hot.size() - 1)], r = hot[test::rand_int(0, (int)hot.size() - 1)];
                if (l > r) swap(l, r);
                r += test::rand_int(0, 1);
                F acc = M::e();
                for (auto it2 = a.lower_bound(l); it2 != a.end() && it2->first < r; ++it2) acc = M::op(acc, it2->second);
                CHECK(st.query(l, r) == acc);
                CHECK(st.get(l) == (a.count(l) ? a[l] : M::e()));
            }
        }
    }
    test::pass();
}
