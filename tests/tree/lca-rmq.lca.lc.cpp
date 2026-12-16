// problem: https://judge.yosupo.jp/problem/lca
#include <bits/stdc++.h>
using namespace std;
#include "tree/lca-rmq.h"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<vector<int>> adj(n);
    for (int i = 1; i < n; i++) {
        int p;
        cin >> p;
        adj[p].push_back(i), adj[i].push_back(p);
    }
    LcaRmq t(adj, 0);
    while (q--) {
        int u, v;
        cin >> u >> v;
        cout << t.lca(u, v) << '\n';
    }
}
