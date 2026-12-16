#include "test-utils.h"
#include "graph/incremental-scc.h"

int main() {
    CHECK(incremental_scc(3, {}).empty());
    for (long long it = 0; it < test::iters(3000); it++) {
        int n = test::rand_int(1, 8), m = test::rand_int(0, 16);
        vector<pair<int, int>> edges(m);
        for (auto& [a, b] : edges) a = test::rand_int(0, n - 1), b = test::rand_int(0, n - 1);
        vector<int> expect(m, -1);
        vector<vector<char>> reach(n, vector<char>(n, 0));
        for (int v = 0; v < n; v++) reach[v][v] = 1;
        for (int t = 0; t < m; t++) {
            auto [a, b] = edges[t];
            for (int x = 0; x < n; x++)  // add a -> b to the transitive closure
                for (int y = 0; y < n; y++)
                    if (reach[x][a] && reach[b][y]) reach[x][y] = 1;
            for (int i = 0; i <= t; i++) {
                auto [u, v] = edges[i];
                if (expect[i] == -1 && reach[u][v] && reach[v][u]) expect[i] = t;
            }
        }
        CHECK_EQ(incremental_scc(n, edges), expect);
    }
    // long cycle closed by the last edge
    int n = 2000;
    vector<pair<int, int>> e;
    for (int v = 0; v + 1 < n; v++) e.push_back({v, v + 1});
    e.push_back({n - 1, 0});
    auto t = incremental_scc(n, e);
    for (int x : t) CHECK_EQ(x, n - 1);
    test::pass();
}
