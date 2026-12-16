// problem: https://judge.yosupo.jp/problem/vertex_add_subtree_sum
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
    for (int i = 1; i < n; i++) {
        int p;
        cin >> p;
        adj[p].push_back(i), adj[i].push_back(p);
    }
    HLD h(adj, 0);
    FenwickTree<long long> fw(n);
    for (int v = 0; v < n; v++) fw.add(h.pos[v], a[v]);
    while (q--) {
        int t, u;
        cin >> t >> u;
        if (t == 0) {
            long long x;
            cin >> x;
            fw.add(h.pos[u], x);
        } else {
            auto [l, r] = h.subtree(u);
            cout << fw.sum(l, r) << '\n';
        }
    }
}
