// problem: https://judge.yosupo.jp/problem/frequency_table_of_tree_distance
#include <bits/stdc++.h>
using namespace std;
#include "tree/centroid-decomposition.h"
#include "poly/convolution-any-mod.h"

using ull = unsigned long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<vector<int>> adj(n);
    for (int i = 0; i < n - 1; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b), adj[b].push_back(a);
    }
    vector<ull> ans(n, 0);  // ordered pairs, distance >= 1
    vector<int> dep(n), par(n);
    CentroidDecomposition cd(adj, [&](int c, const vector<char>& removed) {
        // depth counts of the whole component (c at depth 0) and of each part
        vector<ull> total = {1};
        auto add_pairs = [&](const vector<ull>& cnt, int sign) {
            auto sq = convolution_u64(cnt, cnt);
            for (size_t d = 1; d < sq.size() && d < ans.size(); d++) ans[d] += sign > 0 ? sq[d] : -sq[d];
        };
        for (int v : adj[c]) {
            if (removed[v]) continue;
            vector<ull> cnt = {0};
            vector<int> order = {v};
            dep[v] = 1, par[v] = c;
            for (size_t i = 0; i < order.size(); i++) {
                int u = order[i];
                if ((int)cnt.size() <= dep[u]) cnt.resize(dep[u] + 1, 0);
                cnt[dep[u]]++;
                for (int w : adj[u])
                    if (w != par[u] && !removed[w]) dep[w] = dep[u] + 1, par[w] = u, order.push_back(w);
            }
            if (total.size() < cnt.size()) total.resize(cnt.size(), 0);
            for (size_t d = 0; d < cnt.size(); d++) total[d] += cnt[d];
            add_pairs(cnt, -1);
        }
        add_pairs(total, +1);
    });
    for (int d = 1; d < n; d++) cout << ans[d] / 2 << (d + 1 < n ? ' ' : '\n');
}
