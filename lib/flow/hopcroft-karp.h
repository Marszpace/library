/**
 * Title: Hopcroft-Karp Bipartite Matching
 * Description: Maximum matching between left vertices [0, nl) and right vertices [0, nr):
 *   BFS layers from all free left vertices, then vertex-disjoint shortest augmenting paths.
 *   min_vertex_cover gives a minimum vertex cover (König), whose complement is a maximum
 *   independent set.
 * Usage:
 *   HopcroftKarp hk(nl, nr);
 *   hk.add_edge(l, r);
 *   int k = hk.max_matching();
 *   hk.match_l[l];  hk.match_r[r];               // partner or -1
 *   auto [cover_l, cover_r] = hk.min_vertex_cover();   // call after max_matching
 * Complexity: O(m sqrt(n)).
 * Notes: Recursive DFS (depth up to the augmenting path length).
 */
#pragma once
#include <cassert>

struct HopcroftKarp {
    int nl, nr;
    vector<vector<int>> adj;
    vector<int> match_l, match_r, dist;

    HopcroftKarp(int nl_, int nr_) : nl(nl_), nr(nr_), adj(nl_), match_l(nl_, -1), match_r(nr_, -1) {}

    void add_edge(int l, int r) {
        assert(0 <= l && l < nl && 0 <= r && r < nr);
        adj[l].push_back(r);
    }

    int max_matching() {
        int res = 0;
        for (int l = 0; l < nl; l++) res += match_l[l] != -1;
        while (bfs()) {
            for (int l = 0; l < nl; l++) {
                if (match_l[l] == -1 && dfs(l)) res++;
            }
        }
        return res;
    }

    // Alternating BFS from free left vertices: cover = unvisited left + visited right.
    pair<vector<int>, vector<int>> min_vertex_cover() const {
        vector<char> vis_l(nl, false), vis_r(nr, false);
        queue<int> q;
        for (int l = 0; l < nl; l++) {
            if (match_l[l] == -1) vis_l[l] = true, q.push(l);
        }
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
        vector<int> cl, cr;
        for (int l = 0; l < nl; l++) {
            if (!vis_l[l]) cl.push_back(l);
        }
        for (int r = 0; r < nr; r++) {
            if (vis_r[r]) cr.push_back(r);
        }
        return {cl, cr};
    }

private:
    bool bfs() {  // dist[l] = layer of left vertex l; true if a free right vertex is reachable
        dist.assign(nl, -1);
        queue<int> q;
        for (int l = 0; l < nl; l++) {
            if (match_l[l] == -1) dist[l] = 0, q.push(l);
        }
        bool found = false;
        while (!q.empty()) {
            int l = q.front();
            q.pop();
            for (int r : adj[l]) {
                int l2 = match_r[r];
                if (l2 == -1) found = true;
                else if (dist[l2] == -1) dist[l2] = dist[l] + 1, q.push(l2);
            }
        }
        return found;
    }
    bool dfs(int l) {
        for (int r : adj[l]) {
            int l2 = match_r[r];
            if (l2 == -1 || (dist[l2] == dist[l] + 1 && dfs(l2))) {
                match_l[l] = r, match_r[r] = l;
                return true;
            }
        }
        dist[l] = -1;  // dead end for this phase
        return false;
    }
};
