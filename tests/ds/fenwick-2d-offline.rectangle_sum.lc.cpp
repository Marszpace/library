// problem: https://judge.yosupo.jp/problem/rectangle_sum
#include <bits/stdc++.h>
using namespace std;
#include "ds/fenwick-2d-offline.h"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<array<long long, 3>> pts(n);
    OfflineFenwick2D<long long> f;
    for (auto& [x, y, w] : pts) {
        cin >> x >> y >> w;
        f.reserve(x, y);
    }
    f.build();
    for (auto& [x, y, w] : pts) f.add(x, y, w);
    while (q--) {
        long long l, d, r, u;
        cin >> l >> d >> r >> u;
        cout << f.sum(l, d, r, u) << '\n';
    }
}
