// problem: https://judge.yosupo.jp/problem/unionfind
#include <bits/stdc++.h>
using namespace std;
#include "ds/dsu.h"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    DSU d(n);
    while (q--) {
        int t, u, v;
        cin >> t >> u >> v;
        if (t == 0) {
            d.unite(u, v);
        } else {
            cout << d.same(u, v) << '\n';
        }
    }
}
