// problem: https://judge.yosupo.jp/problem/convolution_mod
#include <bits/stdc++.h>
using namespace std;
#include "math/modint.h"
#include "poly/ntt.h"

using mint = Mint<998244353>;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<mint> a(n), b(m);
    for (auto& x : a) cin >> x;
    for (auto& x : b) cin >> x;
    auto c = convolution(a, b);
    for (size_t i = 0; i < c.size(); i++) cout << c[i] << (i + 1 < c.size() ? ' ' : '\n');
}
