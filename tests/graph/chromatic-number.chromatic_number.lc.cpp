// problem: https://judge.yosupo.jp/problem/chromatic_number
#include <bits/stdc++.h>
using namespace std;
#include "graph/chromatic-number.h"

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<vector<int>> adj(n);
    for (int i = 0; i < m; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        adj[u].push_back(v), adj[v].push_back(u);
    }
    printf("%d\n", chromatic_number(adj));
}
