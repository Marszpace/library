// problem: https://judge.yosupo.jp/problem/line_add_get_min
#include <bits/stdc++.h>
using namespace std;
#include "ds/li-chao-tree.h"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<array<long long, 2>> lines(n);
    for (auto& [a, b] : lines) cin >> a >> b;
    vector<array<long long, 3>> qs(q);
    vector<long long> xs;
    for (auto& [t, u, v] : qs) {
        cin >> t >> u;
        if (t == 0) cin >> v;
        else xs.push_back(u);
    }
    LiChaoTree<long long> lc(xs);
    for (auto [a, b] : lines) lc.add_line(a, b);
    for (auto [t, u, v] : qs) {
        if (t == 0) lc.add_line(u, v);
        else cout << lc.query(u) << '\n';
    }
}
