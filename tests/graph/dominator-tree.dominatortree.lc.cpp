// problem: https://judge.yosupo.jp/problem/dominatortree
#include <bits/stdc++.h>
using namespace std;
#include "graph/dominator-tree.h"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, s;
    cin >> n >> m >> s;
    vector<vector<int>> g(n);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        g[a].push_back(b);
    }
    auto idom = dominator_tree(g, s);
    for (int v = 0; v < n; v++) cout << idom[v] << " \n"[v == n - 1];
}
