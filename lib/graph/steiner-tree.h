/**
 * Title: Minimum Steiner Tree
 * Description: Cheapest set of edges connecting all k terminals of an undirected graph
 *   with non-negative weights (Dreyfus-Wagner). dp[S][v] = cheapest tree containing the
 *   terminals in S and vertex v: merge two trees at v over the splits of S, then grow
 *   with Dijkstra. Returns the edge ids too.
 * Usage:
 *   vector<tuple<int, int, long long>> edges;               // (u, v, w), w >= 0
 *   auto st = steiner_tree(n, edges, terminals);           // nullopt if not connectable
 *   st->cost;  st->edges;                                  // edge ids, distinct
 * Complexity: O(3^k n + 2^k m log m) time, O(2^k n) memory.
 */
#pragma once
#include <cassert>

template <class T>
struct SteinerTree {
    T cost;
    vector<int> edges;
};

template <class T>
optional<SteinerTree<T>> steiner_tree(int n, const vector<tuple<int, int, T>>& edges,
                                      const vector<int>& terminals) {
    int k = (int)terminals.size();
    if (k == 0) return SteinerTree<T>{T(0), {}};
    vector<vector<pair<int, int>>> g(n);  // (to, edge id)
    for (int i = 0; i < (int)edges.size(); i++) {
        auto& [u, v, w] = edges[i];
        assert(w >= T(0));
        g[u].push_back({v, i}), g[v].push_back({u, i});
    }
    const T INF = numeric_limits<T>::max();
    int full = 1 << k;
    vector<vector<T>> dp(full, vector<T>(n, INF));
    // how[S][v]: 0 = base (single terminal), > 0 = merge of (how, S ^ how), < 0 = edge ~how
    vector<vector<int>> how(full, vector<int>(n, 0));
    for (int i = 0; i < k; i++) dp[1 << i][terminals[i]] = T(0);
    using Item = pair<T, int>;
    for (int s = 1; s < full; s++) {
        auto& d = dp[s];
        int low = s & -s;
        for (int sub = (s - 1) & s; sub > 0; sub = (sub - 1) & s) {
            if (!(sub & low)) continue;  // each unordered split once
            for (int v = 0; v < n; v++) {
                if (dp[sub][v] == INF || dp[s ^ sub][v] == INF) continue;
                T c = dp[sub][v] + dp[s ^ sub][v];
                if (c < d[v]) d[v] = c, how[s][v] = sub;
            }
        }
        priority_queue<Item, vector<Item>, greater<Item>> pq;
        for (int v = 0; v < n; v++)
            if (d[v] != INF) pq.push({d[v], v});
        while (!pq.empty()) {
            auto [dv, v] = pq.top();
            pq.pop();
            if (dv != d[v]) continue;
            for (auto [to, id] : g[v]) {
                T c = dv + get<2>(edges[id]);
                if (c < d[to]) d[to] = c, how[s][to] = ~id, pq.push({c, to});
            }
        }
    }
    T cost = dp[full - 1][terminals[0]];
    if (cost == INF) return nullopt;
    vector<int> ids;
    vector<char> used(edges.size(), 0);
    vector<pair<int, int>> stk = {{full - 1, terminals[0]}};
    while (!stk.empty()) {
        auto [s, v] = stk.back();
        stk.pop_back();
        int h = how[s][v];
        if (h > 0) {
            stk.push_back({h, v}), stk.push_back({s ^ h, v});
        } else if (h < 0) {
            int id = ~h;
            if (!used[id]) used[id] = 1, ids.push_back(id);
            auto& [a, b, w] = edges[id];
            stk.push_back({s, a == v ? b : a});
        }
    }
    sort(ids.begin(), ids.end());
    return SteinerTree<T>{cost, ids};
}
