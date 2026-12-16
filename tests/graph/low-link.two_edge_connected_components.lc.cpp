// problem: https://judge.yosupo.jp/problem/two_edge_connected_components
#include <bits/stdc++.h>
using namespace std;
#include "graph/low-link.h"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<pair<int, int>> edges(m);
    for (auto& [a, b] : edges) cin >> a >> b;
    LowLink ll(n, edges);
    auto [k, comp] = ll.two_edge_components();
    vector<vector<int>> groups(k);
    for (int v = 0; v < n; v++) groups[comp[v]].push_back(v);
    cout << k << '\n';
    for (auto& gr : groups) {
        cout << gr.size();
        for (int v : gr) cout << ' ' << v;
        cout << '\n';
    }
}
