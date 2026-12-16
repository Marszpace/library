// problem: https://judge.yosupo.jp/problem/range_chmin_chmax_add_range_sum
#include <bits/stdc++.h>
using namespace std;
#include "ds/lazy-segtree.h"
#include "ds/monoids.h"

using B = LazyChminChmaxAddSum<long long>;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<B::T> a(n);
    for (auto& x : a) {
        long long v;
        cin >> v;
        x = B::leaf(v);
    }
    LazySegTree<B> st(a);
    while (q--) {
        int t, l, r;
        cin >> t >> l >> r;
        if (t == 3) {
            cout << st.query(l, r).sum << '\n';
            continue;
        }
        long long b;
        cin >> b;
        if (t == 0) st.apply(l, r, B::chmin(b));
        if (t == 1) st.apply(l, r, B::chmax(b));
        if (t == 2) st.apply(l, r, B::add(b));
    }
}
