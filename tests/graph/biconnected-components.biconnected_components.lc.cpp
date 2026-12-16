// problem: https://judge.yosupo.jp/problem/biconnected_components
#include <bits/stdc++.h>
using namespace std;
#include "graph/biconnected-components.h"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<pair<int, int>> edges(m);
    for (auto& [a, b] : edges) cin >> a >> b;
    BiconnectedComponents bc(n, edges);
    cout << bc.comps.size() << '\n';
    for (auto& c : bc.comps) {
        cout << c.size();
        for (int v : c) cout << ' ' << v;
        cout << '\n';
    }
}
