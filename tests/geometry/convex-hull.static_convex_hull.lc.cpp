// problem: https://judge.yosupo.jp/problem/static_convex_hull
#include <bits/stdc++.h>
using namespace std;
#include "geometry/convex-hull.h"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<Point<long long>> pts(n);
        for (auto& p : pts) cin >> p;
        auto h = convex_hull(pts);
        cout << h.size() << '\n';
        for (auto& p : h) cout << p << '\n';
    }
}
