// problem: https://judge.yosupo.jp/problem/static_range_sum
#include <bits/stdc++.h>
using namespace std;
#include "ds/monoids.h"
#include "ds/disjoint-sparse-table.h"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    DisjointSparseTable<MonoidSum<long long>> dst(a);
    while (q--) {
        int l, r;
        cin >> l >> r;
        cout << dst.query(l, r) << '\n';
    }
}
