// problem: https://judge.yosupo.jp/problem/eulerian_trail_undirected
#include <bits/stdc++.h>
using namespace std;
#include "graph/euler-path.h"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int tests;
    cin >> tests;
    while (tests--) {
        int n, m;
        cin >> n >> m;
        vector<pair<int, int>> edges(m);
        for (auto& [u, v] : edges) cin >> u >> v;
        auto t = euler_path(n, edges, false);
        if (!t) {
            cout << "No\n";
            continue;
        }
        cout << "Yes\n";
        for (int i = 0; i <= m; i++) cout << t->vertices[i] << " \n"[i == m];
        for (int i = 0; i < m; i++) cout << t->edges[i] << ' ';
        cout << '\n';
    }
}
