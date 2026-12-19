// problem: https://judge.yosupo.jp/problem/lcm_convolution
#include <bits/stdc++.h>
using namespace std;
#include "math/modint.h"
#include "poly/gcd-lcm-convolution.h"

using mint = Mint<998244353>;

int main() {
    int n;
    scanf("%d", &n);
    vector<mint> a(n + 1, 0), b(n + 1, 0);
    for (int i = 1; i <= n; i++) { unsigned v; scanf("%u", &v); a[i] = v; }
    for (int i = 1; i <= n; i++) { unsigned v; scanf("%u", &v); b[i] = v; }
    auto c = lcm_convolution(a, b);
    for (int i = 1; i <= n; i++) printf("%u%c", c[i].val(), i == n ? '\n' : ' ');
}
