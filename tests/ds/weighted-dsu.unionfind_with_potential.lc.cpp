// problem: https://judge.yosupo.jp/problem/unionfind_with_potential
#include <bits/stdc++.h>
using namespace std;
#include "math/modint.h"
#include "ds/weighted-dsu.h"

using mint = Mint<998244353>;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    WeightedDSU<PotentialAdd<mint>> d(n);
    while (q--) {
        int t, u, v;
        cin >> t >> u >> v;
        if (t == 0) {
            long long x;
            cin >> x;
            cout << d.unite(u, v, mint(x)) << '\n';
        } else {
            if (d.same(u, v)) {
                cout << d.diff(u, v) << '\n';
            } else {
                cout << -1 << '\n';
            }
        }
    }
}
