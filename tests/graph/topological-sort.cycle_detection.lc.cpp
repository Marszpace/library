// problem: https://judge.yosupo.jp/problem/cycle_detection
#include <bits/stdc++.h>
using namespace std;
#include "graph/topological-sort.h"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<pair<int, int>> edges(m);
    for (auto& [u, v] : edges) cin >> u >> v;
    auto [vs, es] = find_directed_cycle(n, edges);
    if (es.empty()) {
        cout << -1 << '\n';
        return 0;
    }
    cout << es.size() << '\n';
    for (int e : es) cout << e << '\n';
}
