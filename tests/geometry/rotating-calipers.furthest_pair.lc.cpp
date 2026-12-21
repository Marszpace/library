// problem: https://judge.yosupo.jp/problem/furthest_pair
#include <bits/stdc++.h>
using namespace std;
#include "geometry/rotating-calipers.h"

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
        auto [i, j] = farthest_pair(pts);
        cout << i << ' ' << j << '\n';
    }
}
