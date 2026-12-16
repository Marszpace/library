// problem: https://judge.yosupo.jp/problem/unionfind_with_potential_non_commutative_group
#include <bits/stdc++.h>
using namespace std;
#include "math/modint.h"
#include "ds/weighted-dsu.h"

using mint = Mint<998244353>;

// 2x2 invertible matrices mod p.
struct Mat2Group {
    using T = array<mint, 4>;  // row-major
    static T id() { return {1, 0, 0, 1}; }
    static T op(const T& a, const T& b) {
        return {a[0] * b[0] + a[1] * b[2], a[0] * b[1] + a[1] * b[3],
                a[2] * b[0] + a[3] * b[2], a[2] * b[1] + a[3] * b[3]};
    }
    static T inv(const T& a) {
        mint di = (a[0] * a[3] - a[1] * a[2]).inv();
        return {a[3] * di, -a[1] * di, -a[2] * di, a[0] * di};
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    WeightedDSU<Mat2Group> d(n);
    while (q--) {
        int t, u, v;
        cin >> t >> u >> v;
        if (t == 0) {
            Mat2Group::T x;
            for (auto& e : x) cin >> e;
            cout << d.unite(u, v, x) << '\n';
        } else if (d.same(u, v)) {
            auto r = d.diff(u, v);
            cout << r[0] << ' ' << r[1] << ' ' << r[2] << ' ' << r[3] << '\n';
        } else {
            cout << -1 << '\n';
        }
    }
}
