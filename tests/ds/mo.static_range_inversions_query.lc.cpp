// problem: https://judge.yosupo.jp/problem/static_range_inversions_query
#include <bits/stdc++.h>
using namespace std;
#include "ds/fenwick-tree.h"
#include "ds/mo.h"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<int> a(n);
    for (auto& x : a) cin >> x;
    vector<int> vals(a);
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    for (auto& x : a) x = int(lower_bound(vals.begin(), vals.end(), x) - vals.begin());
    int m = (int)vals.size();
    vector<pair<int, int>> qs(q);
    for (auto& [l, r] : qs) cin >> l >> r;
    FenwickTree<int> fw(m);
    long long inv = 0;
    int size = 0;
    vector<long long> ans(q);
    mo(
        n, qs,
        [&](int i) { inv += fw.prefix(a[i]), fw.add(a[i], 1), size++; },
        [&](int i) { inv += size - fw.prefix(a[i] + 1), fw.add(a[i], 1), size++; },
        [&](int i) { fw.add(a[i], -1), size--, inv -= fw.prefix(a[i]); },
        [&](int i) { fw.add(a[i], -1), size--, inv -= size - fw.prefix(a[i] + 1); },
        [&](int k) { ans[k] = inv; });
    for (auto x : ans) cout << x << '\n';
}
