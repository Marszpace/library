// problem: https://judge.yosupo.jp/problem/static_range_count_distinct
#include <bits/stdc++.h>
using namespace std;
#include "ds/static-range-distinct.h"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<int> a(n);
    for (auto& x : a) cin >> x;
    vector<pair<int, int>> qs(q);
    for (auto& [l, r] : qs) cin >> l >> r;
    for (int x : static_range_distinct(a, qs)) cout << x << '\n';
}
