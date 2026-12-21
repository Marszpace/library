// problem: https://judge.yosupo.jp/problem/minimum_enclosing_circle
#include <bits/stdc++.h>
using namespace std;
#include "geometry/min-enclosing-circle.h"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<Point<long long>> pts(n);
    for (auto& p : pts) cin >> p;
    auto mec = min_enclosing_circle(pts);
    string res(n, '0');
    for (int i = 0; i < n; i++)
        if (mec.locate(pts[i]) == 0) res[i] = '1';
    cout << res << '\n';
}
