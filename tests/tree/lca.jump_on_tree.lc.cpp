// problem: https://judge.yosupo.jp/problem/jump_on_tree
#include <bits/stdc++.h>
using namespace std;
#include "tree/lca.h"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<vector<int>> adj(n);
    for (int i = 0; i < n - 1; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b), adj[b].push_back(a);
    }
    LCA t(adj, 0);
    while (q--) {
        int s, u, k;
        cin >> s >> u >> k;
        cout << t.jump(s, u, k) << '\n';
    }
}
