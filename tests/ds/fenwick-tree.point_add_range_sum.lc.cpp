// problem: https://judge.yosupo.jp/problem/point_add_range_sum
#include <bits/stdc++.h>
using namespace std;
#include "ds/fenwick-tree.h"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    FenwickTree<long long> fw(a);
    while (q--) {
        int t, x, y;
        cin >> t >> x >> y;
        if (t == 0) {
            fw.add(x, y);
        } else {
            cout << fw.sum(x, y) << '\n';
        }
    }
}
