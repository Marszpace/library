// problem: https://judge.yosupo.jp/problem/point_set_range_composite_large_array
#include <bits/stdc++.h>
using namespace std;
#include "math/modint.h"
#include "ds/monoids.h"
#include "ds/dynamic-segtree.h"

using mint = Mint<998244353>;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long n;
    int q;
    cin >> n >> q;
    DynamicSegTree<MonoidAffine<mint>> st(n);
    st.reserve(q * 32);
    while (q--) {
        int t;
        cin >> t;
        if (t == 0) {
            long long p;
            mint c, d;
            cin >> p >> c >> d;
            st.set(p, {c, d});
        } else {
            long long l, r;
            mint x;
            cin >> l >> r >> x;
            cout << MonoidAffine<mint>::eval(st.query(l, r), x) << '\n';
        }
    }
}
