// problem: https://judge.yosupo.jp/problem/dynamic_tree_vertex_add_path_sum
#include <bits/stdc++.h>
using namespace std;
#include "ds/monoids.h"
#include "ds/link-cut-tree.h"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    LinkCutTree<LazyNone<MonoidSum<long long>>> lct(a);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        lct.link(u, v);
    }
    while (q--) {
        int t;
        cin >> t;
        if (t == 0) {
            int u, v, w, x;
            cin >> u >> v >> w >> x;
            lct.cut(u, v);
            lct.link(w, x);
        } else if (t == 1) {
            int p;
            long long x;
            cin >> p >> x;
            lct.set(p, lct.get(p) + x);
        } else {
            int u, v;
            cin >> u >> v;
            cout << lct.query(u, v) << '\n';
        }
    }
}
