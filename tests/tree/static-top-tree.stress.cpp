#include "test-utils.h"
#include "tree-brute.h"
#include "math/modint.h"
#include "tree/static-top-tree.h"

using mint = Mint<998244353>;

// Vertex v has a map x -> b[v] x + c[v], a value a[v] and a flag w[v]. Rooted at r, the answer
// is the sum over v with w[v] = 1 of f_r(f_..(f_v(a[v]))) along the path r -> v (both ends).
struct Spec {
    vector<mint> a, b, c;
    vector<int> w;
    struct Path {
        mint A = 1, B = 0, sum = 0, cnt = 0;  // composite map of the path; total from above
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

mint brute(const BruteTree& bt, const Spec& s, int r) {
    mint total = 0;
    for (int v = 0; v < bt.n; v++) {
        if (!s.w[v]) continue;
        auto p = bt.path(r, v);
        mint x = s.a[v];
        for (int i = (int)p.size() - 1; i >= 0; i--) x = s.b[p[i]] * x + s.c[p[i]];
        total += x;
    }
    return total;
}

int main() {
    for (long long it = 0; it < test::iters(1000); it++) {
        int n = test::rand_int(1, 25), root = test::rand_int(0, n - 1);
        BruteTree bt(n, test::rand_tree(n), root);
        Spec s;
        for (int v = 0; v < n; v++) {
            s.a.push_back(test::rand_int(0, 9)), s.b.push_back(test::rand_int(0, 9));
            s.c.push_back(test::rand_int(0, 9)), s.w.push_back(test::rand_int(0, 1));
        }
        StaticTopTree<Spec> fixed(bt.adj, root, s);
        StaticTopTree<Spec, true> tt(bt.adj, root, s);
        for (int k = 0; k < 30; k++) {
            int v = test::rand_int(0, n - 1);
            mint a = test::rand_int(0, 9), b = test::rand_int(0, 9), c = test::rand_int(0, 9);
            int w = test::rand_int(0, 1);
            for (Spec* sp : {&s, &fixed.spec, &tt.spec}) sp->a[v] = a, sp->b[v] = b, sp->c[v] = c, sp->w[v] = w;
            fixed.update(v), tt.update(v);
            CHECK_EQ(fixed.all().sum, brute(bt, s, root));
            CHECK_EQ(tt.all().sum, brute(bt, s, root));
            int r = test::rand_int(0, n - 1);
            CHECK_EQ(tt.query_root(r).sum, brute(bt, s, r));
        }
        for (int r = 0; r < n; r++) CHECK_EQ(tt.query_root(r).sum, brute(bt, s, r));
    }
    // Depth stays logarithmic on a long path with a broom at the end.
    int n = 1 << 14;
    vector<vector<int>> adj(n);
    for (int v = 1; v < n; v++) {
        int p = v < n / 2 ? v - 1 : test::rand_int(0, v - 1);
        adj[p].push_back(v), adj[v].push_back(p);
    }
    Spec s;
    s.a.assign(n, 1), s.b.assign(n, 1), s.c.assign(n, 0), s.w.assign(n, 1);
    StaticTopTree<Spec> tt(adj, 0, s);
    int depth = 0;
    for (int v = 0; v < n; v++) {
        int d = 0;
        for (int k = tt.vertex_node[v]; k != -1; k = tt.nodes[k].parent) d++;
        depth = max(depth, d);
    }
    CHECK_MSG(depth <= 4 * 15, "depth " + to_string(depth));
    CHECK_EQ(tt.all().cnt, mint(n));
    test::pass();
}
