// problem: https://judge.yosupo.jp/problem/dynamic_sequence_range_affine_range_sum
#include <bits/stdc++.h>
using namespace std;
#include "math/modint.h"
#include "ds/monoids.h"
#include "ds/implicit-treap.h"

using mint = Mint<998244353>;
using S = SumLen<mint>;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<S> a(n);
    for (auto& s : a) {
        mint x;
        cin >> x;
        s = S::leaf(x);
    }
    ImplicitTreap<LazyAffineSum<mint>> tr;
    tr.reserve(n + q);
    int root = tr.build(a);
    while (q--) {
        int t;
        cin >> t;
        if (t == 0) {
            int i;
            mint x;
            cin >> i >> x;
            tr.insert(root, i, S::leaf(x));
        } else if (t == 1) {
            int i;
            cin >> i;
            tr.erase(root, i);
        } else if (t == 2) {
            int l, r;
            cin >> l >> r;
            tr.reverse(root, l, r);
        } else if (t == 3) {
            int l, r;
            mint b, c;
            cin >> l >> r >> b >> c;
            tr.apply(root, l, r, {b, c});
        } else {
            int l, r;
            cin >> l >> r;
            cout << tr.query(root, l, r).sum << '\n';
        }
    }
}
