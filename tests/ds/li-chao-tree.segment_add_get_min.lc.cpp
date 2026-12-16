// problem: https://judge.yosupo.jp/problem/segment_add_get_min
#include <bits/stdc++.h>
using namespace std;
#include "ds/li-chao-tree.h"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<array<long long, 5>> ops(n + q);  // {type, l, r, a, b} or {1, p}
    for (int i = 0; i < n + q; i++) {
        auto& [t, l, r, a, b] = ops[i];
        if (i >= n) cin >> t;
        if (t == 0) cin >> l >> r >> a >> b;
        else cin >> l;
    }
    vector<long long> xs;
    for (auto& op : ops)
        if (op[0] == 1) xs.push_back(op[1]);
    LiChaoTree<long long> lc(xs);
    for (auto [t, l, r, a, b] : ops) {
        if (t == 0) {
            lc.add_segment(a, b, l, r);
        } else {
            long long res = lc.query(l);
            if (res == lc.INF) cout << "INFINITY\n";
            else cout << res << '\n';
        }
    }
}
