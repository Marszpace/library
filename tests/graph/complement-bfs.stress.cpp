#include "test-utils.h"
#include "graph/complement-bfs.h"

int main() {
    CHECK(complement_components({}).empty());
    for (long long it = 0; it < test::iters(3000); it++) {
        int n = test::rand_int(1, 12);
        int m = test::rand_int(0, n * (n - 1) / 2);
        if (it % 2) m = test::rand_int(max(0, n * (n - 1) / 2 - n), n * (n - 1) / 2);  // dense
        auto edges = test::rand_graph(n, m);
        vector<vector<int>> adj(n);
        vector<vector<char>> a(n, vector<char>(n, 0));
        for (auto [u, v] : edges) adj[u].push_back(v), adj[v].push_back(u), a[u][v] = a[v][u] = 1;
        auto bfs = [&](int s) {
            vector<int> d(n, -1);
            queue<int> q;
            d[s] = 0, q.push(s);
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                for (int v = 0; v < n; v++)
                    if (v != u && !a[u][v] && d[v] == -1) d[v] = d[u] + 1, q.push(v);
            }
            return d;
        };
        int s = test::rand_int(0, n - 1);
        CHECK_EQ(complement_bfs(adj, s), bfs(s));
        vector<int> comp(n, -1);
        int cnt = 0;
        for (int v = 0; v < n; v++) {
            if (comp[v] != -1) continue;
            auto d = bfs(v);
            for (int u = 0; u < n; u++)
                if (d[u] != -1) comp[u] = cnt;
            cnt++;
        }
        CHECK_EQ(complement_components(adj), comp);
        CHECK_EQ(complement_search(adj, {s}).count, 1);
    }
    test::pass();
}
