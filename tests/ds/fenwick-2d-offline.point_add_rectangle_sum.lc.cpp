// problem: https://judge.yosupo.jp/problem/point_add_rectangle_sum
#include <bits/stdc++.h>
using namespace std;
#include "ds/fenwick-2d-offline.h"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<array<long long, 3>> init(n);
    for (auto& [x, y, w] : init) cin >> x >> y >> w;
    vector<array<long long, 5>> qs(q);
    OfflineFenwick2D<long long> f;
    for (auto& [x, y, w] : init) f.reserve(x, y);
    for (auto& qq : qs) {
        cin >> qq[0];
        int cnt = qq[0] == 0 ? 3 : 4;
        for (int i = 1; i <= cnt; i++) cin >> qq[i];
        if (qq[0] == 0) f.reserve(qq[1], qq[2]);
    }
    f.build();
    for (auto& [x, y, w] : init) f.add(x, y, w);
    for (auto& qq : qs) {
        if (qq[0] == 0) {
            f.add(qq[1], qq[2], qq[3]);
        } else {
            cout << f.sum(qq[1], qq[2], qq[3], qq[4]) << '\n';
        }
    }
}
