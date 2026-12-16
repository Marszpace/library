// Small independent references for flow tests.
#pragma once
#include "test-utils.h"

namespace brute {
using ll = long long;
// Edmonds-Karp on a capacity matrix.
inline ll max_flow(vector<vector<ll>> cap, int s, int t) {
    int n = (int)cap.size();
    ll total = 0;
    while (true) {
        vector<int> par(n, -1);
        par[s] = s;
        queue<int> q;
        q.push(s);
        while (!q.empty() && par[t] == -1) {
            int u = q.front();
            q.pop();
            for (int v = 0; v < n; v++)
                if (par[v] == -1 && cap[u][v] > 0) par[v] = u, q.push(v);
        }
        if (par[t] == -1) return total;
        ll f = LLONG_MAX;
        for (int v = t; v != s; v = par[v]) f = min(f, cap[par[v]][v]);
        for (int v = t; v != s; v = par[v]) cap[par[v]][v] -= f, cap[v][par[v]] += f;
        total += f;
    }
}
}  // namespace brute
