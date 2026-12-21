// problem: https://judge.yosupo.jp/problem/area_of_union_of_rectangles
#include <bits/stdc++.h>
using namespace std;
#include "geometry/rectangle-union.h"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<array<long long, 4>> rects(n);
    for (auto& [l, d, r, u] : rects) cin >> l >> d >> r >> u;
    cout << rectangle_union_area(rects) << '\n';
}
