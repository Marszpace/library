// problem: https://judge.yosupo.jp/problem/cycle_detection_undirected
#include <bits/stdc++.h>
using namespace std;
#include "graph/undirected-cycle.h"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<pair<int, int>> edges(m);
    for (auto& [u, v] : edges) cin >> u >> v;
    auto [vs, es] = find_undirected_cycle(n, edges);
    if (es.empty()) {
        cout << -1 << '\n';
        return 0;
    }
    cout << vs.size() << '\n';
    for (size_t i = 0; i < vs.size(); i++) cout << vs[i] << (i + 1 < vs.size() ? ' ' : '\n');
    for (size_t i = 0; i < es.size(); i++) cout << es[i] << (i + 1 < es.size() ? ' ' : '\n');
}
