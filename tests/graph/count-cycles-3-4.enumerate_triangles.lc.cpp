// problem: https://judge.yosupo.jp/problem/enumerate_triangles
#include <bits/stdc++.h>
using namespace std;
#include "graph/count-cycles-3-4.h"

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<long long> x(n);
    for (auto& v : x) scanf("%lld", &v);
    vector<pair<int, int>> edges(m);
    for (auto& [u, v] : edges) scanf("%d %d", &u, &v);
    const long long MOD = 998244353;
    long long ans = 0;
    enumerate_triangles(n, edges, [&](int a, int b, int c) { ans = (ans + x[a] * x[b] % MOD * x[c]) % MOD; });
    printf("%lld\n", ans);
}
