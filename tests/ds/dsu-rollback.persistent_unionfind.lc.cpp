// problem: https://judge.yosupo.jp/problem/persistent_unionfind
#include <bits/stdc++.h>
using namespace std;
#include "ds/dsu-rollback.h"

// Offline: versions form a tree (version i is derived from k_i); DFS it with rollback.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<int> t(q), u(q), v(q);
    vector<vector<int>> children(q + 1);  // node 0 = G_{-1}, node i + 1 = G_i
    vector<vector<int>> queries(q + 1);   // queries asked on each version
    for (int i = 0; i < q; i++) {
        int k;
        cin >> t[i] >> k >> u[i] >> v[i];
        if (t[i] == 0) {
            children[k + 1].push_back(i + 1);
        } else {
            queries[k + 1].push_back(i);
        }
    }
    vector<int> ans(q, -1);
    RollbackDSU d(n);
    // Iterative DFS: (node, entering?) pairs.
    vector<pair<int, int>> st = {{0, 1}};
    vector<int> saved(q + 1);
    while (!st.empty()) {
        auto [x, enter] = st.back();
        st.pop_back();
        if (!enter) {
            d.rollback(saved[x]);
            continue;
        }
        saved[x] = d.time();
        if (x > 0) d.unite(u[x - 1], v[x - 1]);
        for (int i : queries[x]) ans[i] = d.same(u[i], v[i]);
        st.push_back({x, 0});
        for (int c : children[x]) st.push_back({c, 1});
    }
    for (int i = 0; i < q; i++) {
        if (t[i] == 1) cout << ans[i] << '\n';
    }
}
