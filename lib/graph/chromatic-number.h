/**
 * Title: Chromatic Number
 * Description: Minimum number of colors in a proper vertex coloring of a small graph.
 *   Counts independent subsets I(S) of every vertex set S; then k colors suffice iff
 *   sum over S of (-1)^(n - |S|) I(S)^k > 0 (inclusion-exclusion over k-tuples of
 *   independent sets covering V). The sum is evaluated modulo two primes.
 * Usage:
 *   vector<vector<int>> adj(n);            // undirected, no self-loops
 *   int c = chromatic_number(adj);         // 0 for n = 0
 * Complexity: O(2^n n) time, O(2^n) memory (8 bytes per subset). n <= ~24.
 * Notes: Randomness-free but modular: the answer is wrong only if both primes divide
 *   the true count at k = chi, which does not happen in practice.
 */
#pragma once
#include <cassert>

inline int chromatic_number(const vector<vector<int>>& adj) {
    int n = (int)adj.size();
    assert(n <= 30);
    if (n == 0) return 0;
    vector<unsigned> nb(n);
    for (int u = 0; u < n; u++)
        for (int v : adj[u]) assert(u != v), nb[u] |= 1u << v;
    int full = 1 << n;
    // ind[S] = number of independent subsets of S (exact: at most 2^n)
    vector<unsigned> ind(full);
    ind[0] = 1;
    for (int s = 1; s < full; s++) {
        int v = __builtin_ctz(s);
        ind[s] = ind[s ^ (1 << v)] + ind[s & ~(nb[v] | 1u << v)];
    }
    int best = n;
    for (unsigned long long mod : {998244353ULL, 1000000007ULL}) {
        vector<unsigned> pw(full, 1);
        for (int k = 1; k < best; k++) {
            unsigned long long total = 0;
            for (int s = 0; s < full; s++) {
                pw[s] = (unsigned)(pw[s] * (ind[s] % mod) % mod);
                total += (n - __builtin_popcount(s)) % 2 ? mod - pw[s] : pw[s];
            }
            if (total % mod) {
                best = k;
                break;
            }
        }
    }
    return best;
}
