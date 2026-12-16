/**
 * Title: Contour Queries (centroid decomposition + Fenwick trees)
 * Description: Values on vertices; queries by distance ranges around a vertex:
 *   sum(p, l, r): sum of a[v] over v with l <= dist(p, v) < r      (with point add)
 *   add_range(p, l, r, x): a[v] += x for those v                    (with point get)
 *   For every centroid c a Fenwick tree indexed by distance to c holds its component; one
 *   more per child part of c removes the double count of the part containing p.
 * Usage:
 *   ContourQuery<long long> cq(adj, a);   // a: initial values (or ContourQuery(adj) for zeros)
 *   cq.add(p, x);  cq.sum(p, l, r);       // point add, contour range sum
 *   cq.add_range(p, l, r, x);  cq.get(p); // contour range add, point get (incl. a[p])
 * Complexity: build O(n log n); every operation O(log^2 n). Memory O(n log n).
 * Notes: the two pairs are independent (add_range does not change what sum sees, and add
 *   does not change get); each pair allocates its Fenwick trees on first use.
 */
#pragma once
#include "ds/fenwick-tree.h"
#include "tree/centroid-decomposition.h"

template <class T>
struct ContourQuery {
    struct Anc {
        int centroid, dist, part;  // part: index of the Fenwick tree of p's child part, or -1
    };
    vector<vector<Anc>> anc;  // anc[v]: v's centroid ancestors (its own included)
    vector<int> whole_len, part_len;
    // For each mode: whole[c] holds c's component by distance to c; parts[i] a child part,
    // by distance to its parent centroid. Mode 0: point add / sum; mode 1: range add / get.
    array<vector<FenwickTree<T>>, 2> whole, parts;
    vector<T> base;  // initial values

    ContourQuery(const vector<vector<int>>& adj, const vector<T>& a = {})
        : anc(adj.size()), base(a.empty() ? vector<T>(adj.size(), T(0)) : a) {
        int n = (int)adj.size();
        whole_len.assign(n, 0);
        vector<int> dist(n, 0);
        CentroidDecomposition cd(adj, [&](int c, const vector<char>& removed) {
            // BFS over c's component, one child part per neighbour.
            anc[c].push_back({c, 0, -1});
            int far = 0;
            for (int s : adj[c]) {
                if (removed[s]) continue;
                int part = (int)part_len.size(), part_far = 0;
                vector<pair<int, int>> q = {{s, c}};  // (vertex, its BFS parent)
                dist[s] = 1;
                for (int i = 0; i < (int)q.size(); i++) {
                    auto [v, from] = q[i];
                    anc[v].push_back({c, dist[v], part});
                    part_far = max(part_far, dist[v]);
                    for (int u : adj[v])
                        if (u != from && !removed[u]) dist[u] = dist[v] + 1, q.push_back({u, v});
                }
                part_len.push_back(part_far + 1);
                far = max(far, part_far);
            }
            whole_len[c] = far + 1;
        });
    }

    void add(int p, T x) {
        ensure(0);
        point_add(p, x);
    }

    T sum(int p, int l, int r) {
        ensure(0);
        T res = T(0);
        for (auto [c, d, part] : anc[p]) {
            res += range(whole[0][c], l - d, r - d);
            if (part != -1) res -= range(parts[0][part], l - d, r - d);
        }
        return res;
    }

    void add_range(int p, int l, int r, T x) {
        ensure(1);
        for (auto [c, d, part] : anc[p]) {
            range_add(whole[1][c], l - d, r - d, x);
            if (part != -1) range_add(parts[1][part], l - d, r - d, x);
        }
    }

    T get(int p) {
        ensure(1);
        T res = base[p];
        for (auto [c, d, part] : anc[p]) {
            res += whole[1][c].prefix(d + 1);
            if (part != -1) res -= parts[1][part].prefix(d + 1);
        }
        return res;
    }

private:
    void ensure(int mode) {
        if (!whole[mode].empty() || anc.empty()) return;
        for (int len : whole_len) whole[mode].emplace_back(len);
        for (int len : part_len) parts[mode].emplace_back(len);
        if (mode == 0)
            for (int v = 0; v < (int)anc.size(); v++) point_add(v, base[v]);
    }

    void point_add(int p, T x) {
        for (auto [c, d, part] : anc[p]) {
            whole[0][c].add(d, x);
            if (part != -1) parts[0][part].add(d, x);
        }
    }

    static T range(const FenwickTree<T>& fw, int l, int r) {
        l = max(l, 0), r = min(r, fw.n);
        return l < r ? fw.sum(l, r) : T(0);
    }
    // Difference array: position i holds a[i] - a[i - 1], so prefix(d + 1) = value at d.
    static void range_add(FenwickTree<T>& fw, int l, int r, T x) {
        l = max(l, 0), r = min(r, fw.n);
        if (l >= r) return;
        fw.add(l, x);
        if (r < fw.n) fw.add(r, -x);
    }
};
