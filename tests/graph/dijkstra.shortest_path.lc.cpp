// problem: https://judge.yosupo.jp/problem/shortest_path
#include <bits/stdc++.h>
using namespace std;
#include "graph/dijkstra.h"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, s, t;
    cin >> n >> m >> s >> t;
    vector<vector<pair<int, long long>>> g(n);
    for (int i = 0; i < m; i++) {
        int a, b;
        long long c;
        cin >> a >> b >> c;
        g[a].push_back({b, c});
    }
    auto sp = dijkstra(g, s);
    if (!sp.reachable(t)) {
        cout << -1 << '\n';
        return 0;
    }
    auto p = sp.path(t);
    cout << sp.dist[t] << ' ' << p.size() - 1 << '\n';
    for (size_t i = 0; i + 1 < p.size(); i++) cout << p[i] << ' ' << p[i + 1] << '\n';
}
