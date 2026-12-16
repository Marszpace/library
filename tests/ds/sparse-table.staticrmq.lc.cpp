// problem: https://judge.yosupo.jp/problem/staticrmq
#include <bits/stdc++.h>
using namespace std;
#include "ds/sparse-table.h"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<int> a(n);
    for (auto& x : a) cin >> x;
    SparseTable st(a, [](int x, int y) { return min(x, y); });
    while (q--) {
        int l, r;
        cin >> l >> r;
        cout << st.query(l, r) << '\n';
    }
}
