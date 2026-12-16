// problem: https://judge.yosupo.jp/problem/maximum_independent_set
#include <bits/stdc++.h>
using namespace std;
#include "graph/max-clique.h"

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<unsigned long long> adj(n, 0);
    for (int i = 0; i < m; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        adj[u] |= 1ULL << v, adj[v] |= 1ULL << u;
    }
    auto s = max_independent_set(adj);
    printf("%d\n", (int)s.size());
    for (size_t i = 0; i < s.size(); i++) printf("%d%c", s[i], i + 1 < s.size() ? ' ' : '\n');
    if (s.empty()) printf("\n");
}
