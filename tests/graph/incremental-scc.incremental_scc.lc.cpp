// problem: https://judge.yosupo.jp/problem/incremental_scc
#include <bits/stdc++.h>
using namespace std;
#include "graph/incremental-scc.h"

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    const long long MOD = 998244353;
    vector<long long> x(n);
    for (auto& v : x) scanf("%lld", &v);
    vector<pair<int, int>> edges(m);
    for (auto& [a, b] : edges) scanf("%d %d", &a, &b);
    auto t = incremental_scc(n, edges);
    vector<vector<int>> at(m);
    for (int i = 0; i < m; i++)
        if (t[i] != -1) at[t[i]].push_back(i);
    DSU dsu(n);
    vector<long long> sum = x;  // sum of x over each DSU root's set
    long long ans = 0;
    for (int i = 0; i < m; i++) {
        for (int e : at[i]) {
            int a = dsu.find(edges[e].first), b = dsu.find(edges[e].second);
            if (a == b) continue;
            ans = (ans + sum[a] * sum[b]) % MOD;
            dsu.unite(a, b);
            sum[dsu.find(a)] = (sum[a] + sum[b]) % MOD;
        }
        printf("%lld\n", ans);
    }
}
