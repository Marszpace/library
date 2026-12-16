/**
 * Title: 2-SAT
 * Description: Boolean variables x_0..x_{n-1} with clauses on two literals. A literal is a
 *   pair (variable, value) meaning "x_var == value". Solved through SCCs of the
 *   implication graph.
 * Usage:
 *   TwoSat ts(n);
 *   ts.either(a, true, b, false);     // x_a || !x_b
 *   ts.implies(a, true, b, true);     // x_a -> x_b
 *   ts.set(a, false);                 // !x_a
 *   ts.at_most_one({{a, true}, {b, true}, {c, false}});   // adds helper variables
 *   int y = ts.add_var();             // a fresh variable
 *   if (ts.solve()) ts.value[a];      // a satisfying assignment
 * Complexity: O(n + clauses); at_most_one adds k - 1 variables and 3(k - 1) clauses.
 */
#pragma once
#include "graph/scc.h"
#include <cassert>

struct TwoSat {
    int n;
    vector<vector<int>> g;  // node 2 * var + value
    vector<bool> value;

    TwoSat(int n_ = 0) : n(n_), g(2 * n_) {}

    int add_var() {
        g.emplace_back(), g.emplace_back();
        return n++;
    }
    static int node(int var, bool val) { return 2 * var + (val ? 1 : 0); }

    void either(int a, bool va, int b, bool vb) {
        assert(0 <= a && a < n && 0 <= b && b < n);
        g[node(a, !va)].push_back(node(b, vb));  // if not the first, then the second
        g[node(b, !vb)].push_back(node(a, va));
    }
    void implies(int a, bool va, int b, bool vb) { either(a, !va, b, vb); }
    void set(int a, bool va) { either(a, va, a, va); }

    void at_most_one(const vector<pair<int, bool>>& lits) {
        if (lits.size() <= 1) return;
        // prev = "some literal so far is true"; each new literal forces prev' and is
        // forbidden when prev already holds.
        auto [pv, pval] = lits[0];
        for (size_t i = 1; i < lits.size(); i++) {
            auto [v, val] = lits[i];
            int nxt = add_var();
            implies(pv, pval, nxt, true);
            implies(v, val, nxt, true);
            implies(pv, pval, v, !val);
            pv = nxt, pval = true;
        }
    }

    bool solve() {
        SCC scc(g);
        value.assign(n, false);
        for (int i = 0; i < n; i++) {
            if (scc.comp[node(i, true)] == scc.comp[node(i, false)]) return false;
            // Pick the literal later in topological order: nothing it implies can reach its negation.
            value[i] = scc.comp[node(i, true)] > scc.comp[node(i, false)];
        }
        return true;
    }
};
