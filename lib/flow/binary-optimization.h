/**
 * Title: Binary Optimization by Min Cut
 * Description: Minimize a sum of costs over x in {0, 1}^n made of unary terms, pairwise
 *   terms and ternary terms, each submodular (pairwise: c01 + c10 >= c00 + c11). Variable
 *   i is a vertex: source side means x_i = 0, sink side x_i = 1. A pairwise term splits
 *   into a constant, two unary terms and one edge i -> j (paid when x_i = 0, x_j = 1). A
 *   ternary term is expanded into multilinear coefficients; its cubic part uses one extra
 *   variable.
 * Usage:
 *   BinaryOptimization<long long> bo(n);
 *   bo.add_unary(i, c0, c1);                       // cost c0 if x_i = 0, c1 if x_i = 1
 *   bo.add_pairwise(i, j, c00, c01, c10, c11);     // cab: cost when x_i = a, x_j = b
 *   bo.add_ternary(i, j, k, {f000, f001, ..., f111});   // index (x_i << 2) | (x_j << 1) | x_k
 *   bo.add_constant(c);
 *   auto [cost, x] = bo.solve();                   // minimum and an optimal x (size n)
 * Complexity: one Dinic run; O(1) vertices and edges per term.
 * Notes: Maximizing: negate everything. A term that is not submodular fails an assert;
 *   flipping the meaning of some variables (x -> 1 - x) can fix bipartite-like models.
 */
#pragma once
#include "flow/dinic.h"
#include <cassert>

template <class T>
struct BinaryOptimization {
    int n, vars;               // n user variables, vars including auxiliary ones
    T constant = 0;
    vector<T> pay_one, pay_zero;          // cost when x = 1 (source -> i), when x = 0 (i -> sink)
    vector<tuple<int, int, T>> pair_edges;  // i -> j: cost when x_i = 0 and x_j = 1

    BinaryOptimization(int n_) : n(n_), vars(n_), pay_one(n_, T(0)), pay_zero(n_, T(0)) {}

    void add_constant(T c) { constant += c; }

    void add_unary(int i, T c0, T c1) {
        if (c0 <= c1) constant += c0, pay_one[i] += c1 - c0;
        else constant += c1, pay_zero[i] += c0 - c1;
    }

    void add_pairwise(int i, int j, T c00, T c01, T c10, T c11) {
        assert(i != j);
        T cross = c01 + c10 - c00 - c11;
        assert(cross >= 0);  // submodular
        // cost = c00 + (c10 - c00) x_i + (c11 - c10) x_j + cross (1 - x_i) x_j
        constant += c00;
        add_unary(i, T(0), c10 - c00);
        add_unary(j, T(0), c11 - c10);
        if (cross > 0) pair_edges.push_back({i, j, cross});
    }

    void add_ternary(int i, int j, int k, array<T, 8> f) {
        // multilinear form: c0 + ci x_i + cj x_j + ck x_k + cij x_i x_j + ... + a x_i x_j x_k
        T ci = f[4] - f[0], cj = f[2] - f[0], ck = f[1] - f[0];
        T cij = f[6] - f[4] - f[2] + f[0], cik = f[5] - f[4] - f[1] + f[0], cjk = f[3] - f[2] - f[1] + f[0];
        T a = f[7] - f[6] - f[5] - f[3] + f[4] + f[2] + f[1] - f[0];
        constant += f[0];
        if (a < 0) {
            int w = new_variable();
            // a x y z = min over w of a w (x + y + z - 2)
            add_unary(w, T(0), -2 * a);
            for (int v : {i, j, k}) add_pairwise(w, v, T(0), T(0), T(0), a);
        } else if (a > 0) {
            // a x y z = a (1 - x - y - z + xy + xz + yz) - a (1-x)(1-y)(1-z), and with w = 1 - w',
            // -a (1-x)(1-y)(1-z) = min over w of -a (1 - w)(1 - x) + ... + 2a (1 - w)
            constant += a, ci -= a, cj -= a, ck -= a, cij += a, cik += a, cjk += a;
            int w = new_variable();
            add_unary(w, 2 * a, T(0));
            for (int v : {i, j, k}) add_pairwise(w, v, -a, T(0), T(0), T(0));
        }
        add_unary(i, T(0), ci), add_unary(j, T(0), cj), add_unary(k, T(0), ck);
        add_pairwise(i, j, T(0), T(0), T(0), cij);
        add_pairwise(i, k, T(0), T(0), T(0), cik);
        add_pairwise(j, k, T(0), T(0), T(0), cjk);
    }

    pair<T, vector<int>> solve() const {
        int src = vars, snk = vars + 1;
        Dinic<T> mf(vars + 2);
        for (int v = 0; v < vars; v++) {
            if (pay_one[v] > 0) mf.add_edge(src, v, pay_one[v]);
            if (pay_zero[v] > 0) mf.add_edge(v, snk, pay_zero[v]);
        }
        for (auto [i, j, c] : pair_edges) mf.add_edge(i, j, c);
        T cost = constant + mf.max_flow(src, snk);
        vector<char> side = mf.min_cut();
        vector<int> x(n);
        for (int v = 0; v < n; v++) x[v] = side[v] ? 0 : 1;
        return {cost, x};
    }

private:
    int new_variable() {
        pay_one.push_back(T(0)), pay_zero.push_back(T(0));
        return vars++;
    }
};
