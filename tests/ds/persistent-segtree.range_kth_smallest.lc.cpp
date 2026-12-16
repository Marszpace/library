// problem: https://judge.yosupo.jp/problem/range_kth_smallest
#include <bits/stdc++.h>
using namespace std;
#include "ds/monoids.h"
#include "ds/persistent-segtree.h"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<int> a(n);
    for (auto& x : a) cin >> x;
    vector<int> vals = a;
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int m = (int)vals.size();
    PersistentSegTree<MonoidSum<int>> pst(m);
    vector<int> roots = {pst.build(vector<int>(m, 0))};
    for (int i = 0; i < n; i++) {
        int c = int(lower_bound(vals.begin(), vals.end(), a[i]) - vals.begin());
        roots.push_back(pst.set(roots[i], c, pst.get(roots[i], c) + 1));
    }
    while (q--) {
        int l, r, k;
        cin >> l >> r >> k;
        cout << vals[pst.kth(roots[l], roots[r], k)] << '\n';
    }
}
