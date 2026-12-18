/**
 * Title: Global Minimum Cut (Stoer-Wagner)
 * Description: Minimum weight edge cut splitting an undirected graph into two non-empty
 *   parts. Each phase grows a set by repeatedly adding the most tightly connected vertex;
 *   the last vertex's connection weight is a minimum s-t cut for the last two vertices,
 *   which are then merged.
 * Usage:
 *   vector<vector<long long>> w(n, vector<long long>(n, 0));  // symmetric, w >= 0, n >= 2
 *   w[u][v] += c, w[v][u] += c;
 *   auto [cut, side] = global_min_cut(w);      // side: vertices of one part
 * Complexity: O(n^3).
 */
#pragma once
#include <cassert>

template <class T>
pair<T, vector<int>> global_min_cut(vector<vector<T>> w) {
    int n = (int)w.size();
    assert(n >= 2);
    vector<vector<int>> group(n);  // original vertices merged into each super-vertex
    for (int v = 0; v < n; v++) group[v] = {v};
    vector<char> merged(n, false);
    T best = numeric_limits<T>::max();
    vector<int> best_side;
    for (int phase = 0; phase + 1 < n; phase++) {
        vector<T> conn(n, T(0));
        vector<char> added(n, false);
        int prev = -1, last = -1;
        for (int step = 0; step < n - phase; step++) {
            int pick = -1;
            for (int v = 0; v < n; v++)
                if (!merged[v] && !added[v] && (pick == -1 || conn[v] > conn[pick])) pick = v;
            added[pick] = true, prev = last, last = pick;
            for (int v = 0; v < n; v++) conn[v] += w[pick][v];
        }
        if (conn[last] - w[last][last] < best) best = conn[last] - w[last][last], best_side = group[last];
        // merge last into prev
        group[prev].insert(group[prev].end(), group[last].begin(), group[last].end());
        for (int v = 0; v < n; v++) w[prev][v] += w[last][v], w[v][prev] = w[prev][v];
        merged[last] = true;
    }
    sort(best_side.begin(), best_side.end());
    return {best, best_side};
}
