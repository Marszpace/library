// problem: https://judge.yosupo.jp/problem/subset_convolution
#include <bits/stdc++.h>
using namespace std;
#include "math/modint.h"
#include "poly/subset-convolution.h"

using mint = Mint<998244353>;

int main() {
    int k;
    scanf("%d", &k);
    vector<mint> a(1 << k), b(1 << k);
    for (auto& x : a) { unsigned v; scanf("%u", &v); x = v; }
    for (auto& x : b) { unsigned v; scanf("%u", &v); x = v; }
    auto c = subset_convolution(a, b);
    for (size_t i = 0; i < c.size(); i++) printf("%u%c", c[i].val(), i + 1 == c.size() ? '\n' : ' ');
}
