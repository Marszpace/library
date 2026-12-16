// problem: https://judge.yosupo.jp/problem/sort_points_by_argument
#include <bits/stdc++.h>
using namespace std;
#include "geometry/point.h"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<Point<long long>> v(n);
    for (auto& p : v) cin >> p;
    sort(v.begin(), v.end(), polar_cmp<long long>);
    for (auto& p : v) cout << p << '\n';
}
