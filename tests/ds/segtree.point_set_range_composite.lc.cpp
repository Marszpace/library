// problem: https://judge.yosupo.jp/problem/point_set_range_composite
#include <bits/stdc++.h>
using namespace std;
#include "math/modint.h"
#include "ds/segtree.h"
#include "ds/monoids.h"

using mint = Mint<998244353>;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<pair<mint, mint>> f(n);
    for (auto& [a, b] : f) cin >> a >> b;
    SegTree<MonoidAffine<mint>> st(f);
    while (q--) {
        int t;
        cin >> t;
        if (t == 0) {
            int p;
            mint c, d;
            cin >> p >> c >> d;
            st.set(p, {c, d});
        } else {
            int l, r;
            mint x;
            cin >> l >> r >> x;
            cout << MonoidAffine<mint>::eval(st.query(l, r), x) << '\n';
        }
    }
}
