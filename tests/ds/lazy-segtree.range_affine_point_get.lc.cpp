// problem: https://judge.yosupo.jp/problem/range_affine_point_get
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
        int t;
        cin >> t;
        if (t == 0) {
            int l, r;
            mint b, c;
            cin >> l >> r >> b >> c;
            st.apply(l, r, {b, c});
        } else {
            int i;
            cin >> i;
            cout << st.get(i).sum << '\n';
        }
    }
}
