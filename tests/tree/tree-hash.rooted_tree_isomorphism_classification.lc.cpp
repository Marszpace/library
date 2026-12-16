// problem: https://judge.yosupo.jp/problem/rooted_tree_isomorphism_classification
#include <bits/stdc++.h>
using namespace std;
#include "tree/tree-hash.h"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<vector<int>> adj(n);
    for (int v = 1; v < n; v++) {
        int p;
        cin >> p;
        adj[p].push_back(v), adj[v].push_back(p);
    }
    TreeHasher h;
    auto id = h.rooted(adj, 0);
    cout << h.ids.size() << '\n';
    for (int v = 0; v < n; v++) cout << id[v] << " \n"[v == n - 1];
}
