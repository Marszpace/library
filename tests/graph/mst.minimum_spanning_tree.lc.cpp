// problem: https://judge.yosupo.jp/problem/minimum_spanning_tree
#include <bits/stdc++.h>
using namespace std;
#include "graph/mst.h"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<tuple<int, int, long long>> edges(m);
    for (auto& [a, b, c] : edges) cin >> a >> b >> c;
    auto [cost, ids] = kruskal(n, edges);
    cout << cost << '\n';
    for (size_t i = 0; i < ids.size(); i++) cout << ids[i] << (i + 1 < ids.size() ? ' ' : '\n');
}
