// problem: https://judge.yosupo.jp/problem/point_set_tree_path_composite_sum
#include <bits/stdc++.h>
using namespace std;
#include "math/modint.h"
#include "tree/static-top-tree.h"

using mint = Mint<998244353>;

// Edges are subdivided: vertex n + e carries f_e (and no value); original vertices carry a_v
// and the identity map. P(r, v) = composite of the maps on the path r -> v applied to a_v.
struct Spec {
    vector<mint> a, b, c;
    vector<int> w;
    struct Path {
        mint A = 1, B = 0, sum = 0, cnt = 0;
    };
    struct Point {
        mint sum = 0, cnt = 0;
    };
    Path vertex(int v) const { return {b[v], c[v], w[v] * (b[v] * a[v] + c[v]), w[v]}; }
    Path add_vertex(const Point& p, int v) const {
        Path x = vertex(v);
        x.sum += b[v] * p.sum + c[v] * p.cnt, x.cnt += p.cnt;
        return x;
    }
    Path compress(const Path& t, const Path& u) const {
        return {t.A * u.A, t.A * u.B + t.B, t.sum + t.A * u.sum + t.B * u.cnt, t.cnt + u.cnt};
    }
    Point rake(const Point& x, const Point& y) const { return {x.sum + y.sum, x.cnt + y.cnt}; }
    Point to_point(const Path& p) const { return {p.sum, p.cnt}; }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    int m = 2 * n - 1;
    Spec s;
    s.a.assign(m, 0), s.b.assign(m, 1), s.c.assign(m, 0), s.w.assign(m, 0);
    for (int v = 0; v < n; v++) cin >> s.a[v], s.w[v] = 1;
    vector<vector<int>> adj(m);
    for (int e = 0; e < n - 1; e++) {
        int u, v;
        cin >> u >> v >> s.b[n + e] >> s.c[n + e];
        adj[u].push_back(n + e), adj[n + e].push_back(u);
        adj[v].push_back(n + e), adj[n + e].push_back(v);
    }
    StaticTopTree<Spec, true> tt(adj, 0, s);
    while (q--) {
        int t, i, r;
        cin >> t >> i;
        if (t == 0) {
            cin >> tt.spec.a[i] >> r;
            tt.update(i);
        } else {
            cin >> tt.spec.b[n + i] >> tt.spec.c[n + i] >> r;
            tt.update(n + i);
        }
        cout << tt.query_root(r).sum << '\n';
    }
}
