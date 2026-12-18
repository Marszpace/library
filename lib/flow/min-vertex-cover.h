/**
 * Title: Minimum Vertex Cover in a Bipartite Graph (König)
 * Description: From a maximum matching, a minimum vertex cover: run an alternating BFS
 *   from the free left vertices; the cover is the unvisited left vertices plus the visited
 *   right ones. |cover| = |matching|. Its complement is a maximum independent set.
 * Usage:
 *   // adj[l] = right neighbours of left vertex l; match_l[l] = partner or -1 (a MAXIMUM matching)
 *   auto [cover_l, cover_r] = konig_vertex_cover(adj, nr, match_l);   // sorted vertex ids
 *   // max independent set: left vertices not in cover_l + right vertices not in cover_r
 * Complexity: O(n + m).
 * Notes: HopcroftKarp::min_vertex_cover and Kuhn::min_vertex_cover call this.
 */
#pragma once

inline pair<vector<int>, vector<int>> konig_vertex_cover(const vector<vector<int>>& adj, int nr,
                                                         const vector<int>& match_l) {
    int nl = (int)adj.size();
    vector<int> match_r(nr, -1);
    for (int l = 0; l < nl; l++)
        if (match_l[l] != -1) match_r[match_l[l]] = l;
    vector<char> vis_l(nl, false), vis_r(nr, false);
    queue<int> q;
    for (int l = 0; l < nl; l++)
        if (match_l[l] == -1) vis_l[l] = true, q.push(l);
    while (!q.empty()) {
        int l = q.front();
        q.pop();
        for (int r : adj[l]) {
            if (vis_r[r] || match_l[l] == r) continue;
            vis_r[r] = true;
            int l2 = match_r[r];
            if (l2 != -1 && !vis_l[l2]) vis_l[l2] = true, q.push(l2);
        }
    }
    vector<int> cover_l, cover_r;
    for (int l = 0; l < nl; l++)
        if (!vis_l[l]) cover_l.push_back(l);
    for (int r = 0; r < nr; r++)
        if (vis_r[r]) cover_r.push_back(r);
    return {cover_l, cover_r};
}
