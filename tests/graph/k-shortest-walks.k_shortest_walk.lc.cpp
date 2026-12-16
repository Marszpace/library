// problem: https://judge.yosupo.jp/problem/k_shortest_walk
#include <bits/stdc++.h>
using namespace std;
#include "graph/k-shortest-walks.h"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, s, t, k;
    cin >> n >> m >> s >> t >> k;
    vector<tuple<int, int, long long>> edges(m);
    for (auto& [a, b, c] : edges) cin >> a >> b >> c;
    auto d = k_shortest_walks<long long>(n, edges, s, t, k);
    for (int i = 0; i < k; i++) cout << (i < (int)d.size() ? d[i] : -1) << '\n';
}
