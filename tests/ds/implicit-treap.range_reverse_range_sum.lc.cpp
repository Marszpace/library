// problem: https://judge.yosupo.jp/problem/range_reverse_range_sum
#include <bits/stdc++.h>
using namespace std;
#include "ds/monoids.h"
#include "ds/implicit-treap.h"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    ImplicitTreap<LazyNone<MonoidSum<long long>>> tr;
    tr.reserve(n);
    int root = tr.build(a);
    while (q--) {
        int t, l, r;
        cin >> t >> l >> r;
        if (t == 0) tr.reverse(root, l, r);
        else cout << tr.query(root, l, r) << '\n';
    }
}
