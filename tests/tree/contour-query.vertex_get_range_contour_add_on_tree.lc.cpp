// problem: https://judge.yosupo.jp/problem/vertex_get_range_contour_add_on_tree
#include <bits/stdc++.h>
using namespace std;
#include "tree/contour-query.h"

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
    ContourQuery<long long> cq(adj, a);
    while (q--) {
        int t, p;
        cin >> t >> p;
        if (t == 0) {
            int l, r;
            long long x;
            cin >> l >> r >> x;
            cq.add_range(p, l, r, x);
        } else {
            cout << cq.get(p) << '\n';
        }
    }
}
