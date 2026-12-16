// problem: https://judge.yosupo.jp/problem/tree_diameter
#include <bits/stdc++.h>
using namespace std;
#include "tree/tree-diameter.h"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<vector<pair<int, long long>>> g(n);
    for (int i = 0; i < n - 1; i++) {
        int a, b;
        long long c;
        cin >> a >> b >> c;
        g[a].push_back({b, c}), g[b].push_back({a, c});
    }
    auto [len, path] = tree_diameter(g);
    cout << len << ' ' << path.size() << '\n';
    for (size_t i = 0; i < path.size(); i++) cout << path[i] << (i + 1 < path.size() ? ' ' : '\n');
}
