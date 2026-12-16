// problem: https://judge.yosupo.jp/problem/vertex_add_range_contour_sum_on_tree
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
            long long x;
            cin >> x;
            cq.add(p, x);
        } else {
            int l, r;
            cin >> l >> r;
            cout << cq.sum(p, l, r) << '\n';
        }
    }
}
