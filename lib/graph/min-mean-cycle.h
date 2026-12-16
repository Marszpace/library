/**
 * Title: Minimum Mean Cycle (Karp)
 * Description: The directed cycle minimising (total weight) / (number of edges), as an exact
 *   fraction num / den (den > 0), plus one such cycle. With d_k(v) = the lightest walk of
 *   exactly k edges ending at v (starting anywhere), the optimum is
 *   min over v of max over k < n of (d_n(v) - d_k(v)) / (n - k).
 * Usage:
 *   auto c = min_mean_cycle<long long>(n, edges);  // edges: vector<tuple<int, int, T>>
 *   if (c) c->num, c->den, c->edges;              // edge ids of the cycle, in order
 * Complexity: O(nm) time, O(n^2) memory.
 * Notes: nullopt if the graph is acyclic. Comparing fractions multiplies values of size
 *   n * max|w| by n: use __int128 if that overflows. For the maximum mean, negate weights.
 */
#pragma once

template <class T>
struct MeanCycle {
    T num;
    int den;
    vector<int> edges;
};

template <class T>
optional<MeanCycle<T>> min_mean_cycle(int n, const vector<tuple<int, int, T>>& edges) {
    // d[k][v] and the edge that ends the walk (-1: none of length k; at k = 0 every vertex
    // is a start with an empty walk).
    vector<vector<T>> d(n + 1, vector<T>(n, T(0)));
    vector<vector<int>> last(n + 1, vector<int>(n, -1));
    vector<vector<char>> ok(n + 1, vector<char>(n, false));
    fill(ok[0].begin(), ok[0].end(), true);
    for (int k = 1; k <= n; k++)
        for (int i = 0; i < (int)edges.size(); i++) {
            auto [u, v, w] = edges[i];
            if (ok[k - 1][u] && (!ok[k][v] || d[k - 1][u] + w < d[k][v]))
                d[k][v] = d[k - 1][u] + w, last[k][v] = i, ok[k][v] = true;
        }
    // less(a/b, c/e) for positive denominators
    auto less_frac = [](T a, int b, T c, int e) { return a * e < c * b; };
    optional<pair<T, int>> best;
    int best_v = -1;
    for (int v = 0; v < n; v++) {
        if (!ok[n][v]) continue;
        optional<pair<T, int>> worst;  // max over k of (d_n - d_k) / (n - k)
        for (int k = 0; k < n; k++) {
            if (!ok[k][v]) continue;
            pair<T, int> f = {d[n][v] - d[k][v], n - k};
            if (!worst || less_frac(worst->first, worst->second, f.first, f.second)) worst = f;
        }
        if (worst && (!best || less_frac(worst->first, worst->second, best->first, best->second)))
            best = worst, best_v = v;
    }
    if (!best) return nullopt;
    // The n-edge walk into best_v repeats a vertex; among the cycles it splits into, the one
    // with the smallest mean is optimal.
    vector<int> walk_v = {best_v}, walk_e;
    for (int k = n, v = best_v; k > 0; k--) {
        int e = last[k][v];
        walk_e.push_back(e);
        v = get<0>(edges[e]);
        walk_v.push_back(v);
    }
    reverse(walk_v.begin(), walk_v.end()), reverse(walk_e.begin(), walk_e.end());
    optional<MeanCycle<T>> res;
    vector<int> pos(n, -1), stk_v, stk_e;  // walk prefix with cycles removed
    for (int i = 0; i <= n; i++) {
        int v = walk_v[i];
        if (pos[v] != -1) {  // cycle: the stack from pos[v] plus edge i - 1
            vector<int> cyc(stk_e.begin() + pos[v], stk_e.end());
            cyc.push_back(walk_e[i - 1]);
            T sum = T(0);
            for (int e : cyc) sum += get<2>(edges[e]);
            int len = (int)cyc.size();
            if (!res || less_frac(sum, len, res->num, res->den)) res = MeanCycle<T>{sum, len, cyc};
            while ((int)stk_v.size() > pos[v] + 1) {
                pos[stk_v.back()] = -1;
                stk_v.pop_back(), stk_e.pop_back();
            }
        } else {
            if (i > 0) stk_e.push_back(walk_e[i - 1]);
            pos[v] = (int)stk_v.size(), stk_v.push_back(v);
        }
    }
    res->num = best->first, res->den = best->second;  // same value, in Karp's form
    return res;
}
