/**
 * Title: Virtual Tree (auxiliary tree)
 * Description: For a set S of k vertices, the smallest tree containing S that is closed
 *   under LCA: S plus the LCAs of preorder-adjacent vertices, at most 2k - 1 vertices.
 *   Each virtual edge (parent[i], vertices[i]) stands for the tree path between them.
 * Usage:
 *   LcaRmq t(adj, root);
 *   VirtualTree vt = virtual_tree(t, S);  // S: any vertices (duplicates fine)
 *   vt.vertices[i];  vt.parent[i];        // in preorder; parent[0] = -1 (the root of S's LCA)
 *   t.dist(vt.parent[i], vt.vertices[i]); // length of the virtual edge
 * Complexity: O(k log k).
 * Notes: parent[i] is a vertex id (not an index); vertices[0] is the LCA of all of S.
 */
#pragma once
#include "tree/lca-rmq.h"

struct VirtualTree {
    vector<int> vertices, parent;
};

inline VirtualTree virtual_tree(const LcaRmq& t, vector<int> s) {
    auto by_tin = [&](int a, int b) { return t.tin[a] < t.tin[b]; };
    sort(s.begin(), s.end(), by_tin);
    s.erase(unique(s.begin(), s.end()), s.end());
    int k = (int)s.size();
    for (int i = 0; i + 1 < k; i++) s.push_back(t.lca(s[i], s[i + 1]));
    sort(s.begin(), s.end(), by_tin);
    s.erase(unique(s.begin(), s.end()), s.end());
    // In a preorder list closed under adjacent LCAs, the parent of s[i] is lca(s[i-1], s[i]).
    VirtualTree vt{s, vector<int>(s.size(), -1)};
    for (int i = 1; i < (int)s.size(); i++) vt.parent[i] = t.lca(s[i - 1], s[i]);
    return vt;
}
