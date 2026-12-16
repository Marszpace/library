// problem: https://judge.yosupo.jp/problem/dynamic_graph_vertex_add_component_sum
#include <bits/stdc++.h>
using namespace std;
#include "ds/dynamic-connectivity.h"

struct Op {
    bool is_edge;
    int u, v;
    long long x;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<long long> sum(n);
    for (auto& x : sum) cin >> x;
    OfflineTimeSegTree<Op> seg(q);
    map<pair<int, int>, int> added;
    vector<int> ask(q, -1);
    for (int t = 0; t < q; t++) {
        int type, u, v = 0;
        long long x = 0;
        cin >> type >> u;
        if (type <= 1) cin >> v;
        if (type == 2) cin >> x;
        if (u > v && type <= 1) swap(u, v);
        if (type == 0) added[{u, v}] = t;
        else if (type == 1) seg.add(added[{u, v}], t, {true, u, v, 0}), added.erase({u, v});
        else if (type == 2) seg.add(t, q, {false, u, 0, x});
        else ask[t] = u;
    }
    for (auto [e, t] : added) seg.add(t, q, {true, e.first, e.second, 0});
    RollbackDSU dsu(n);
    vector<array<long long, 3>> hist;  // {root, absorbed root or -1, added value}
    seg.run(
        [&](const Op& op) {
            if (op.is_edge) {
                int a = dsu.find(op.u), b = dsu.find(op.v);
                if (dsu.unite(a, b)) {
                    if (dsu.find(a) != a) swap(a, b);  // a: the new root
                    sum[a] += sum[b];
                    hist.push_back({a, b, 0});
                } else {
                    hist.push_back({-1, -1, 0});
                }
            } else {
                int r = dsu.find(op.u);
                sum[r] += op.x;
                hist.push_back({r, -1, op.x});
            }
        },
        [&](const Op& op) {
            auto [r, b, x] = hist.back();
            hist.pop_back();
            if (op.is_edge) {
                if (r != -1) sum[r] -= sum[b], dsu.rollback(dsu.time() - 1);
            } else {
                sum[r] -= x;
            }
        },
        [&](int t) {
            if (ask[t] != -1) cout << sum[dsu.find(ask[t])] << '\n';
        });
}
