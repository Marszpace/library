/**
 * Title: Intersection of Two Tree Paths
 * Description: The common part of the paths a-b and c-d is either empty or a path x-y,
 *   where x, y are the two deepest of lca(a, c), lca(a, d), lca(b, c), lca(b, d).
 *   Works with any tree structure Tr that has lca(u, v), dist(u, v) and depth[v]
 *   (tree/lca.h, tree/lca-rmq.h, tree/hld.h).
 * Usage:
 *   LcaRmq t(adj, root);
 *   optional<pair<int, int>> p = path_intersection(t, a, b, c, d);   // {x, y} or nullopt
 *   int common = p ? t.dist(p->first, p->second) + 1 : 0;           // shared vertices
 *   int in_union = t.dist(a, b) + t.dist(c, d) + 2 - common;        // vertices in the union
 *   on_path(t, a, b, v);                                            // v on the path a-b
 * Complexity: a constant number of LCA queries.
 */
#pragma once

template <class Tr>
bool on_path(const Tr& t, int a, int b, int v) {
    return t.dist(a, v) + t.dist(v, b) == t.dist(a, b);
}

template <class Tr>
optional<pair<int, int>> path_intersection(const Tr& t, int a, int b, int c, int d) {
    array<int, 4> cand = {t.lca(a, c), t.lca(a, d), t.lca(b, c), t.lca(b, d)};
    sort(cand.begin(), cand.end(), [&](int u, int v) { return t.depth[u] > t.depth[v]; });
    int x = cand[0], y = cand[1];
    if (!on_path(t, a, b, x) || !on_path(t, c, d, x)) return nullopt;
    return pair<int, int>{x, y};
}
