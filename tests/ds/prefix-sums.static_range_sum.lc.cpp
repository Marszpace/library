// problem: https://judge.yosupo.jp/problem/static_range_sum
#include <bits/stdc++.h>
using namespace std;
#include "ds/prefix-sums.h"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    PrefixSum<long long> ps(a);
    while (q--) {
        int l, r;
        cin >> l >> r;
        cout << ps.sum(l, r) << '\n';
    }
}
