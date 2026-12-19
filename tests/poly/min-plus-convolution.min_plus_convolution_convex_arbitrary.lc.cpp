// problem: https://judge.yosupo.jp/problem/min_plus_convolution_convex_arbitrary
#include <bits/stdc++.h>
using namespace std;
#include "poly/min-plus-convolution.h"

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<long long> a(n), b(m);
    for (auto& x : a) scanf("%lld", &x);
    for (auto& x : b) scanf("%lld", &x);
    auto c = min_plus_convex_arbitrary(a, b);
    for (size_t i = 0; i < c.size(); i++) printf("%lld%c", c[i], i + 1 == c.size() ? '\n' : ' ');
}
