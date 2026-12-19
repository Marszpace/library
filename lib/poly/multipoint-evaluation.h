/**
 * Title: Multipoint Evaluation and Polynomial Interpolation
 * Description: Subproduct tree: node polynomials prod (x - x_i) over index ranges.
 *   Evaluation pushes f mod (node) down the tree (f(x_i) = f mod (x - x_i)), switching to
 *   Horner on small ranges. Interpolation: with M = prod (x - x_i) and weights
 *   w_i = y_i / M'(x_i), the polynomial sum_i w_i M / (x - x_i) is merged bottom-up as
 *   L * M_right + R * M_left.
 * Usage:
 *   vector<mint> ys = multipoint_evaluation(f, xs);   // ys[i] = f(xs[i]); NTT prime
 *   vector<mint> c = polynomial_interpolation(xs, ys);   // distinct xs; deg < n
 * Complexity: O(n log^2 n) (n = 2^17 in ~1 s).
 */
#pragma once
#include "poly/fps.h"
#include <cassert>

template <class mint>
struct SubproductTree {
    int n;
    vector<mint> xs;
    vector<vector<mint>> node;  // node[v] = prod of (x - x_i) for i in v's range

    explicit SubproductTree(const vector<mint>& xs_) : n((int)xs_.size()), xs(xs_), node(4 * max(n, 1)) {
        if (n) build(1, 0, n);
    }

    void build(int v, int l, int r) {
        if (r - l == 1) {
            node[v] = {-xs[l], mint(1)};
            return;
        }
        int mid = (l + r) / 2;
        build(2 * v, l, mid), build(2 * v + 1, mid, r);
        node[v] = convolution(node[2 * v], node[2 * v + 1]);
    }

    // g has degree < r - l (already reduced mod node[v]); writes g(x_i) for i in [l, r).
    void evaluate(int v, int l, int r, vector<mint> g, vector<mint>& out) const {
        if (r - l <= 64) {  // Horner is faster than more remainders here
            for (int i = l; i < r; i++) {
                mint acc = 0;
                for (int j = (int)g.size() - 1; j >= 0; j--) acc = acc * xs[i] + g[j];
                out[i] = acc;
            }
            return;
        }
        int mid = (l + r) / 2;
        evaluate(2 * v, l, mid, poly_divmod(g, node[2 * v]).second, out);
        evaluate(2 * v + 1, mid, r, poly_divmod(g, node[2 * v + 1]).second, out);
    }

    // sum_i w_i * prod_{j != i, j in [l, r)} (x - x_j)
    vector<mint> combine(int v, int l, int r, const vector<mint>& w) const {
        if (r - l == 1) return {w[l]};
        int mid = (l + r) / 2;
        vector<mint> a = convolution(combine(2 * v, l, mid, w), node[2 * v + 1]);
        vector<mint> b = convolution(combine(2 * v + 1, mid, r, w), node[2 * v]);
        if (a.size() < b.size()) swap(a, b);
        for (size_t i = 0; i < b.size(); i++) a[i] += b[i];
        return a;
    }
};

template <class mint>
vector<mint> multipoint_evaluation(const vector<mint>& f, const vector<mint>& xs) {
    if (xs.empty()) return {};
    SubproductTree<mint> tree(xs);
    vector<mint> out(xs.size());
    tree.evaluate(1, 0, tree.n, poly_divmod(f, tree.node[1]).second, out);
    return out;
}

template <class mint>
vector<mint> polynomial_interpolation(const vector<mint>& xs, const vector<mint>& ys) {
    assert(xs.size() == ys.size());
    if (xs.empty()) return {};
    SubproductTree<mint> tree(xs);
    vector<mint> d(xs.size());  // M'(x_i) = prod_{j != i} (x_i - x_j)
    tree.evaluate(1, 0, tree.n, poly_divmod(fps_derivative(tree.node[1]), tree.node[1]).second, d);
    vector<mint> w = batch_inverse(d);
    for (size_t i = 0; i < w.size(); i++) w[i] *= ys[i];
    vector<mint> res = tree.combine(1, 0, tree.n, w);
    res.resize(xs.size());
    return res;
}
