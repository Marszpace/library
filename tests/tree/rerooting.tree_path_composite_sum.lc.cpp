// problem: https://judge.yosupo.jp/problem/tree_path_composite_sum
#include <bits/stdc++.h>
using namespace std;
#include "math/modint.h"
#include "tree/rerooting.h"

using mint = Mint<998244353>;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<mint> a(n), b(n - 1), c(n - 1);
    for (auto& x : a) cin >> x;
    vector<vector<pair<int, int>>> g(n);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v >> b[i] >> c[i];
        g[u].push_back({v, i}), g[v].push_back({u, i});
    }
    using T = pair<mint, mint>;  // (sum of P over the part, number of vertices)
    auto res = rerooting<T>(
        g, {0, 0}, [](const T& x, const T& y) { return T{x.first + y.first, x.second + y.second}; },
        [&](const T& x, int e) { return T{b[e] * x.first + c[e] * x.second, x.second}; },
        [&](const T& x, int v) { return T{x.first + a[v], x.second + 1}; });
    for (int v = 0; v < n; v++) cout << res[v].first << (v + 1 < n ? ' ' : '\n');
}
