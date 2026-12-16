// problem: https://judge.yosupo.jp/problem/range_affine_range_sum
#include <bits/stdc++.h>
using namespace std;
#include "math/modint.h"
#include "ds/lazy-segtree.h"
#include "ds/monoids.h"

using mint = Mint<998244353>;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<SumLen<mint>> a(n);
    for (auto& x : a) {
        mint v;
        cin >> v;
        x = SumLen<mint>::leaf(v);
    }
    LazySegTree<LazyAffineSum<mint>> st(a);
    while (q--) {
        int t, l, r;
        cin >> t >> l >> r;
        if (t == 0) {
            mint b, c;
            cin >> b >> c;
            st.apply(l, r, {b, c});
        } else {
            cout << st.query(l, r).sum << '\n';
        }
    }
}
