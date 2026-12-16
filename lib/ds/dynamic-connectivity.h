/**
 * Title: Offline Dynamic Connectivity (segment tree over time)
 * Description: OfflineTimeSegTree<Op>: each operation is active on a time interval [l, r);
 *   run() walks the segment tree over times 0..T-1, applying the operations of a node on the
 *   way down and undoing them (in reverse order) on the way up, and calls leaf(t) when
 *   exactly the operations active at time t are applied. Any structure with undo works
 *   (rollback DSU, DSU with component sums, linear basis, ...).
 *   DynamicConnectivity: the common case, edges inserted / erased over time on a RollbackDSU.
 * Usage:
 *   DynamicConnectivity dc(n, T);         // times 0..T-1 (e.g. one per query)
 *   dc.insert_edge(t, u, v);              // edge present from time t on (multi-edges fine)
 *   dc.erase_edge(t, u, v);               // ... until just before time t
 *   dc.run([&](int t, const RollbackDSU& d) { ans[t] = d.count(); });
 *
 *   OfflineTimeSegTree<Op> seg(T);  seg.add(l, r, op);
 *   seg.run([&](const Op& op) { ... }, [&](const Op& op) { undo ... }, [&](int t) { ... });
 * Complexity: O(T + k log T) applies and undoes for k operations; with the DSU,
 *   O(k log T log n) overall.
 */
#pragma once
#include "ds/dsu-rollback.h"
#include <cassert>

template <class Op>
struct OfflineTimeSegTree {
    int T;
    vector<vector<Op>> seg;  // seg[k]: operations covering node k's whole time range

    OfflineTimeSegTree(int T_) : T(T_), seg(4 * max(T_, 1)) {}

    void add(int l, int r, const Op& op) {
        l = max(l, 0), r = min(r, T);
        if (l < r) add_rec(1, 0, T, l, r, op);
    }

    template <class Apply, class Undo, class Leaf>
    void run(Apply apply, Undo undo, Leaf leaf) {
        if (T > 0) run_rec(1, 0, T, apply, undo, leaf);
    }

private:
    void add_rec(int k, int l, int r, int ql, int qr, const Op& op) {
        if (qr <= l || r <= ql) return;
        if (ql <= l && r <= qr) {
            seg[k].push_back(op);
            return;
        }
        int m = (l + r) / 2;
        add_rec(2 * k, l, m, ql, qr, op);
        add_rec(2 * k + 1, m, r, ql, qr, op);
    }

    template <class Apply, class Undo, class Leaf>
    void run_rec(int k, int l, int r, Apply& apply, Undo& undo, Leaf& leaf) {
        for (const Op& op : seg[k]) apply(op);
        if (r - l == 1) {
            leaf(l);
        } else {
            int m = (l + r) / 2;
            run_rec(2 * k, l, m, apply, undo, leaf);
            run_rec(2 * k + 1, m, r, apply, undo, leaf);
        }
        for (int i = (int)seg[k].size() - 1; i >= 0; i--) undo(seg[k][i]);
    }
};

struct DynamicConnectivity {
    int n, T;
    OfflineTimeSegTree<pair<int, int>> seg;
    map<pair<int, int>, vector<int>> open;  // edge -> start times of its open copies

    DynamicConnectivity(int n_, int T_) : n(n_), T(T_), seg(T_) {}

    void insert_edge(int t, int u, int v) { open[key(u, v)].push_back(t); }

    void erase_edge(int t, int u, int v) {
        auto it = open.find(key(u, v));
        assert(it != open.end() && !it->second.empty());
        seg.add(it->second.back(), t, key(u, v));
        it->second.pop_back();
        if (it->second.empty()) open.erase(it);
    }

    // leaf(t, dsu): dsu holds exactly the edges present at time t.
    template <class Leaf>
    void run(Leaf leaf) {
        for (auto& [e, starts] : open)
            for (int s : starts) seg.add(s, T, e);
        open.clear();
        RollbackDSU dsu(n);
        vector<int> marks;
        auto apply = [&](const pair<int, int>& e) {
            marks.push_back(dsu.time());
            dsu.unite(e.first, e.second);
        };
        auto undo = [&](const pair<int, int>&) {
            dsu.rollback(marks.back());
            marks.pop_back();
        };
        seg.run(apply, undo, [&](int t) { leaf(t, (const RollbackDSU&)dsu); });
    }

private:
    static pair<int, int> key(int u, int v) { return {min(u, v), max(u, v)}; }
};
