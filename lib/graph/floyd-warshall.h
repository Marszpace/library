/**
 * Title: Floyd-Warshall
 * Description: All-pairs shortest paths in place on a distance matrix. Pairs whose
 *   distance is unbounded below (a path through a negative cycle) become -INF.
 * Usage:
 *   const long long INF = numeric_limits<long long>::max();
 *   vector<vector<long long>> d(n, vector<long long>(n, INF));
 *   d[i][i] = 0;  d[u][v] = min(d[u][v], w);     // for each edge
 *   bool neg = floyd_warshall(d);                // true iff some negative cycle exists
 *   // d[i][j]: INF if unreachable, numeric_limits<long long>::lowest() if unbounded
 * Complexity: O(n^3).
 * Notes: Path recovery: keep nxt[i][j] (first hop), set nxt[i][j] = nxt[i][k] on improvement.
 */
#pragma once

template <class T>
bool floyd_warshall(vector<vector<T>>& d) {
    const T INF = numeric_limits<T>::max(), NEG_INF = numeric_limits<T>::lowest();
    const T LOW = NEG_INF / 2;  // negative cycles can shrink values fast: clamp to avoid overflow
    int n = (int)d.size();
    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            if (d[i][k] == INF) continue;
            for (int j = 0; j < n; j++) {
                if (d[k][j] == INF) continue;
                T via = max(d[i][k] + d[k][j], LOW);
                if (via < d[i][j]) d[i][j] = via;
            }
        }
    }
    bool neg = false;
    for (int k = 0; k < n; k++) neg = neg || d[k][k] < T(0);
    if (!neg) return false;
    // i -> j is unbounded iff some k on a negative cycle has i -> k and k -> j.
    for (int k = 0; k < n; k++) {
        if (d[k][k] >= T(0)) continue;
        for (int i = 0; i < n; i++) {
            if (d[i][k] == INF) continue;
            for (int j = 0; j < n; j++) {
                if (d[k][j] != INF) d[i][j] = NEG_INF;
            }
        }
    }
    return true;
}
