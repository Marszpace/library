/**
 * Title: Directed MST (minimum arborescence, Chu-Liu/Edmonds in O(m log n))
 * Description: Cheapest set of edges in which every vertex is reachable from root (each
 *   non-root vertex gets exactly one incoming edge). Tarjan's version: every vertex picks
 *   its cheapest incoming edge from a skew heap; when the picks close a cycle, the cycle is
 *   contracted (heaps melded, weights shifted lazily). Contractions are undone at the end
 *   to recover the actual edges.
 * Usage:
 *   auto r = directed_mst<long long>(n, edges, root);    // edges: vector<tuple<int, int, T>>
 *   if (r) r->cost, r->parent[v], r->edge[v];            // edge index into edges; root: -1
 * Complexity: O(m log m).
 * Notes: nullopt if some vertex is unreachable from root. Negative weights are fine.
 */
#pragma once
#include "ds/dsu-rollback.h"

template <class T>
struct DirectedMST {
    T cost;
    vector<int> parent, edge;
};

template <class T>
optional<DirectedMST<T>> directed_mst(int n, const vector<tuple<int, int, T>>& edges, int root) {
    int m = (int)edges.size();
    // Skew heap over edge ids keyed by (current) weight, with a lazy add per node.
    vector<int> lc(m, -1), rc(m, -1);
    vector<T> key(m), lazy(m, T(0));
    for (int i = 0; i < m; i++) key[i] = get<2>(edges[i]);
    auto push = [&](int x) {
        for (int c : {lc[x], rc[x]})
            if (c != -1) key[c] += lazy[x], lazy[c] += lazy[x];
        lazy[x] = T(0);
    };
    vector<int> spine;
    auto meld = [&](int a, int b) {  // iterative: a single meld can be deep
        spine.clear();
        while (a != -1 && b != -1) {
            if (key[b] < key[a]) swap(a, b);
            push(a);
            spine.push_back(a);
            a = rc[a];
        }
        int rest = a == -1 ? b : a;
        for (int i = (int)spine.size() - 1; i >= 0; i--) {
            int x = spine[i];
            rc[x] = rest;
            swap(lc[x], rc[x]);
            rest = x;
        }
        return rest;
    };
    auto pop = [&](int a) {
        push(a);
        return meld(lc[a], rc[a]);
    };
    vector<int> heap(n, -1);
    for (int i = 0; i < m; i++) heap[get<1>(edges[i])] = meld(heap[get<1>(edges[i])], i);

    RollbackDSU dsu(n);
    T cost = T(0);
    vector<int> seen(n, -1), path(n), in(n, -1), picked(n);  // in[v]: chosen edge into v
    seen[root] = root;
    struct Cycle {
        int rep, time;
        vector<int> cycle_edges;
    };
    vector<Cycle> cycles;
    for (int s = 0; s < n; s++) {
        int u = s, len = 0;
        while (seen[u] < 0) {  // follow cheapest incoming edges until a known vertex
            if (heap[u] == -1) return nullopt;
            int e = heap[u];
            T w = key[e];
            lazy[e] -= w, key[e] -= w;  // later edges into u cost relative to this one
            heap[u] = pop(e);
            picked[len] = e, path[len++] = u, seen[u] = s;
            cost += w;
            u = dsu.find(get<0>(edges[e]));
            if (seen[u] == s) {  // closed a cycle: contract it into one vertex
                int merged = -1, end = len, time = dsu.time(), x;
                do {
                    x = path[--len];
                    merged = meld(merged, heap[x]);
                } while (dsu.unite(u, x));
                u = dsu.find(u);
                heap[u] = merged, seen[u] = -1;
                cycles.push_back({u, time, vector<int>(picked.begin() + len, picked.begin() + end)});
            }
        }
        for (int i = 0; i < len; i++) in[dsu.find(get<1>(edges[picked[i]]))] = picked[i];
    }
    // Expand cycles, newest first: the edge entering a cycle replaces the cycle edge into
    // the same original vertex; the other cycle edges stay.
    for (int i = (int)cycles.size() - 1; i >= 0; i--) {
        auto& [rep, time, cyc] = cycles[i];
        dsu.rollback(time);
        int entering = in[rep];
        for (int e : cyc) in[dsu.find(get<1>(edges[e]))] = e;
        in[dsu.find(get<1>(edges[entering]))] = entering;
    }
    DirectedMST<T> res{cost, vector<int>(n, -1), vector<int>(n, -1)};
    for (int v = 0; v < n; v++) {
        if (v == root) continue;
        res.edge[v] = in[v], res.parent[v] = get<0>(edges[in[v]]);
    }
    return res;
}
