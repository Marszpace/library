// problem: https://judge.yosupo.jp/problem/convolution_mod_2_64
#include <bits/stdc++.h>
using namespace std;
#include "poly/convolution-any-mod.h"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<unsigned long long> a(n), b(m);
    for (auto& x : a) cin >> x;
    for (auto& x : b) cin >> x;
    auto c = convolution_u64(a, b);
    for (size_t i = 0; i < c.size(); i++) cout << c[i] << (i + 1 < c.size() ? ' ' : '\n');
}
