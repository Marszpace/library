// problem: https://judge.yosupo.jp/problem/convolution_mod_1000000007
#include <bits/stdc++.h>
using namespace std;
#include "math/modint.h"
#include "poly/convolution-any-mod.h"

using mint = Mint<1000000007>;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<mint> a(n), b(m);
    for (auto& x : a) cin >> x;
    for (auto& x : b) cin >> x;
    auto c = convolution_any_mod(a, b);
    for (size_t i = 0; i < c.size(); i++) cout << c[i] << (i + 1 < c.size() ? ' ' : '\n');
}
