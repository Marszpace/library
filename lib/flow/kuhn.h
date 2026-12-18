/**
 * Title: Kuhn's Bipartite Matching
 * Description: Maximum matching between left [0, nl) and right [0, nr) by DFS augmenting
 *   paths. Simpler than Hopcroft-Karp, and incremental: augment(l) tries to match one more
 *   left vertex without unmatching anyone, which gives greedy algorithms such as
 *   "maximum weight matching when weights are on the left vertices" (try them by
 *   decreasing weight).
 * Usage:
 *   Kuhn km(nl, nr);
 *   km.add_edge(l, r);
 *   int k = km.max_matching();
 *   bool ok = km.augment(l);                    // one augmenting search from l
 *   km.match_l[l];  km.match_r[r];              // partner or -1
 *   auto [cover_l, cover_r] = km.min_vertex_cover();
 * Complexity: O(n m) worst case; max_matching repeats rounds without clearing marks
 *   in between, which is fast in practice. augment is O(n + m).
 * Notes: max_matching searches in a random order (fixed seed) and shuffles adj, which
 *   defeats inputs built against a fixed order. For n, m around 1e5 or more prefer
 *   flow/hopcroft-karp.h. Recursive DFS (depth up to the augmenting path length).
 */
#pragma once
#include "flow/min-vertex-cover.h"
#include <cassert>

struct Kuhn {
    int nl, nr;
    vector<vector<int>> adj;
    vector<int> match_l, match_r, seen;  // seen[r] == stamp: r was visited in this search
    int stamp = 0;

    Kuhn(int nl_, int nr_) : nl(nl_), nr(nr_), adj(nl_), match_l(nl_, -1), match_r(nr_, -1), seen(nr_, 0) {}

    void add_edge(int l, int r) {
        assert(0 <= l && l < nl && 0 <= r && r < nr);
        adj[l].push_back(r);
    }

    bool augment(int l) {
        assert(match_l[l] == -1);
        stamp++;
        return dfs(l);
    }

    int max_matching() {
        // random orders defeat inputs built against a fixed search order
        mt19937 rng(0x5eed);
        vector<int> order(nl);
        iota(order.begin(), order.end(), 0);
        shuffle(order.begin(), order.end(), rng);
        for (auto& a : adj) shuffle(a.begin(), a.end(), rng);
        bool progress = true;
        while (progress) {  // one round: every free left vertex searches, marks shared
            progress = false;
            stamp++;
            for (int l : order)
                if (match_l[l] == -1 && dfs(l)) progress = true;
        }
        return nl - (int)count(match_l.begin(), match_l.end(), -1);
    }

    pair<vector<int>, vector<int>> min_vertex_cover() const { return konig_vertex_cover(adj, nr, match_l); }

private:
    bool dfs(int l) {
        for (int r : adj[l]) {
            if (seen[r] == stamp) continue;
            seen[r] = stamp;
            if (match_r[r] == -1 || dfs(match_r[r])) {
                match_l[l] = r, match_r[r] = l;
                return true;
            }
        }
        return false;
    }
};
