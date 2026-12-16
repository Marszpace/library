/**
 * Title: Maximum Clique / Maximum Independent Set
 * Description: Exact maximum clique of a graph with at most 64 vertices, given as
 *   adjacency bitmasks. Branch and bound: candidates are greedily colored, and a branch
 *   is cut when |clique| + #colors cannot beat the best found (Tomita's MCQ).
 *   max_independent_set runs it on the complement graph.
 * Usage:
 *   vector<unsigned long long> adj(n);     // adj[u] >> v & 1: edge u-v (symmetric, no loops)
 *   adj[u] |= 1ULL << v, adj[v] |= 1ULL << u;
 *   vector<int> c = max_clique(adj);       // vertex ids, increasing
 *   vector<int> s = max_independent_set(adj);
 * Complexity: exponential; fast for n <= 64 on random graphs, and for n <= ~40 always.
 * Notes: For n > 64 use a bitset version of the same code.
 */
#pragma once
#include <cassert>

struct MaxCliqueSolver {
    using ull = unsigned long long;
    vector<ull> adj;
    vector<int> best, cur;

    void expand(ull cand) {
        // greedy coloring: order[i] gets color[i]; colors are non-decreasing along order
        vector<int> order, color;
        ull uncolored = cand;
        for (int c = 1; uncolored; c++) {
            ull avail = uncolored;
            while (avail) {
                int v = __builtin_ctzll(avail);
                avail &= ~adj[v] & ~(1ULL << v);
                uncolored &= ~(1ULL << v);
                order.push_back(v), color.push_back(c);
            }
        }
        for (int i = (int)order.size() - 1; i >= 0; i--) {
            if (cur.size() + color[i] <= best.size()) return;
            int v = order[i];
            cur.push_back(v);
            ull next = cand & adj[v];
            if (next) expand(next);
            else if (cur.size() > best.size()) best = cur;
            cur.pop_back();
            cand &= ~(1ULL << v);
        }
    }
};

inline vector<int> max_clique(const vector<unsigned long long>& adj) {
    int n = (int)adj.size();
    assert(n <= 64);
    if (n == 0) return {};
    MaxCliqueSolver s{adj, {}, {}};
    s.expand(n == 64 ? ~0ULL : (1ULL << n) - 1);
    sort(s.best.begin(), s.best.end());
    return s.best;
}

inline vector<int> max_independent_set(const vector<unsigned long long>& adj) {
    int n = (int)adj.size();
    unsigned long long all = n == 64 ? ~0ULL : (1ULL << n) - 1;
    vector<unsigned long long> comp(n);
    for (int v = 0; v < n; v++) comp[v] = ~adj[v] & all & ~(1ULL << v);
    return max_clique(comp);
}
