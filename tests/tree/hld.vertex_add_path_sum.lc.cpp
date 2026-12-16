// problem: https://judge.yosupo.jp/problem/vertex_add_path_sum
#include <bits/stdc++.h>
using namespace std;
#include "tree/hld.h"
#include "ds/fenwick-tree.h"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    vector<vector<int>> adj(n);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v), adj[v].push_back(u);
    }
    HLD h(adj, 0);
    FenwickTree<long long> fw(n);
    for (int v = 0; v < n; v++) fw.add(h.pos[v], a[v]);
    while (q--) {
        int t;
        cin >> t;
        if (t == 0) {
            int p;
            long long x;
            cin >> p >> x;
            fw.add(h.pos[p], x);
        } else {
            int u, v;
            cin >> u >> v;
            long long s = 0;
            for (auto [l, r, up] : h.path(u, v)) s += fw.sum(l, r);
            cout << s << '\n';
        }
    }
}
