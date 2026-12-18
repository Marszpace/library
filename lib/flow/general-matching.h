/**
 * Title: Maximum Matching in a General Graph (Edmonds' Blossom, Tutte Matrix)
 * Description: GeneralMatching: Edmonds' algorithm. A BFS grows an alternating tree from
 *   each free vertex; an edge between two even vertices closes an odd cycle (blossom),
 *   which is contracted by pointing its vertices' base at the cycle's top, until an
 *   augmenting path to a free vertex appears.
 *   tutte_matching_size: the matching size only, as rank / 2 of the Tutte matrix with
 *   random entries modulo a prime (Monte Carlo).
 * Usage:
 *   GeneralMatching gm(n);
 *   gm.add_edge(u, v);                          // undirected; self-loops are ignored
 *   int k = gm.max_matching();
 *   gm.match[v];                                // partner or -1
 *   int k2 = tutte_matching_size(n, edges);     // vector<pair<int, int>> edges
 * Complexity: max_matching O(n^3) (n <= ~1000); tutte_matching_size O(n^3).
 * Notes: tutte_matching_size may undercount with probability <= n / (2^31 - 1).
 */
#pragma once
#include <cassert>

struct GeneralMatching {
    int n;
    vector<vector<int>> adj;
    vector<int> match;

    GeneralMatching(int n_) : n(n_), adj(n_), match(n_, -1) {}

    void add_edge(int u, int v) {
        assert(0 <= u && u < n && 0 <= v && v < n);
        if (u != v) adj[u].push_back(v), adj[v].push_back(u);
    }

    int max_matching() {
        for (int v = 0; v < n; v++)  // greedy start
            if (match[v] == -1)
                for (int u : adj[v])
                    if (match[u] == -1) {
                        match[u] = v, match[v] = u;
                        break;
                    }
        for (int v = 0; v < n; v++)
            if (match[v] == -1) {
                int end = find_augmenting_path(v);
                for (int u = end; u != -1;) {  // flip the path end ... root
                    int p = parent[u], next = match[p];
                    match[u] = p, match[p] = u, u = next;
                }
            }
        return (n - (int)count(match.begin(), match.end(), -1)) / 2;
    }

private:
    // parent[odd vertex] = the even vertex it was reached from; base[v] = blossom base of v
    vector<int> parent, base, queue_;
    vector<char> even, in_blossom;

    int find_lca(int a, int b) const {  // lowest common base of a and b in the tree
        vector<char> seen(n, false);
        while (true) {
            a = base[a], seen[a] = true;
            if (match[a] == -1) break;  // a is the root
            a = parent[match[a]];
        }
        while (true) {
            b = base[b];
            if (seen[b]) return b;
            b = parent[match[b]];
        }
    }
    // Walk from v up to the base b, re-pointing parents so the cycle can be traversed
    // either way; child is the vertex across the edge that closed the cycle.
    void mark_path(int v, int b, int child) {
        while (base[v] != b) {
            in_blossom[base[v]] = in_blossom[base[match[v]]] = true;
            parent[v] = child;
            child = match[v];
            v = parent[match[v]];
        }
    }
    int find_augmenting_path(int root) {
        parent.assign(n, -1), base.resize(n), even.assign(n, false);
        iota(base.begin(), base.end(), 0);
        even[root] = true, queue_.assign(1, root);
        for (size_t h = 0; h < queue_.size(); h++) {
            int v = queue_[h];
            for (int to : adj[v]) {
                if (base[v] == base[to] || match[v] == to) continue;
                if (to == root || (match[to] != -1 && parent[match[to]] != -1)) {
                    // to is even too: contract the blossom through v and to
                    int b = find_lca(v, to);
                    in_blossom.assign(n, false);
                    mark_path(v, b, to), mark_path(to, b, v);
                    for (int u = 0; u < n; u++)
                        if (in_blossom[base[u]]) {
                            base[u] = b;
                            if (!even[u]) even[u] = true, queue_.push_back(u);
                        }
                } else if (parent[to] == -1) {
                    parent[to] = v;
                    if (match[to] == -1) return to;  // augmenting path found
                    even[match[to]] = true, queue_.push_back(match[to]);
                }
            }
        }
        return -1;
    }
};

inline int tutte_matching_size(int n, const vector<pair<int, int>>& edges, unsigned seed = 12345) {
    const long long MOD = 2147483647;  // prime 2^31 - 1: products fit in long long
    auto power = [&](long long b, long long e) {
        long long r = 1;
        for (b %= MOD; e; e >>= 1, b = b * b % MOD)
            if (e & 1) r = r * b % MOD;
        return r;
    };
    mt19937 rng(seed);
    vector<vector<long long>> a(n, vector<long long>(n, 0));
    for (auto [u, v] : edges) {
        if (u == v) continue;
        long long x = (long long)(rng() % (MOD - 1)) + 1;
        a[u][v] = x, a[v][u] = MOD - x;  // skew-symmetric
    }
    int rank = 0;
    for (int col = 0; col < n && rank < n; col++) {
        int piv = -1;
        for (int r = rank; r < n && piv == -1; r++)
            if (a[r][col]) piv = r;
        if (piv == -1) continue;
        swap(a[piv], a[rank]);
        long long inv = power(a[rank][col], MOD - 2);
        for (int r = rank + 1; r < n; r++) {
            if (!a[r][col]) continue;
            long long f = a[r][col] * inv % MOD;
            for (int c = col; c < n; c++) a[r][c] = ((a[r][c] - f * a[rank][c]) % MOD + MOD) % MOD;
        }
        rank++;
    }
    return rank / 2;
}
