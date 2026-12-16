// problem: https://judge.yosupo.jp/problem/directedmst
#include <bits/stdc++.h>
using namespace std;
#include "graph/directed-mst.h"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, s;
    cin >> n >> m >> s;
    vector<tuple<int, int, long long>> edges(m);
    for (auto& [a, b, c] : edges) cin >> a >> b >> c;
    auto r = directed_mst<long long>(n, edges, s);
    cout << r->cost << '\n';
    for (int v = 0; v < n; v++) cout << (v == s ? s : r->parent[v]) << " \n"[v == n - 1];
}
