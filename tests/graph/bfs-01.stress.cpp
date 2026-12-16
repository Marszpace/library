#include "test-utils.h"
#include "graph/bfs-01.h"

int main() {
    for (long long it = 0; it < test::iters(3000); it++) {
        int n = test::rand_int(1, 15), m = test::rand_int(0, 40);
        vector<vector<pair<int, int>>> g(n);
        vector<vector<int>> w(n, vector<int>(n, INT_MAX));
        for (int i = 0; i < m; i++) {
            int u = test::rand_int(0, n - 1), v = test::rand_int(0, n - 1), c = test::rand_int(0, 1);
            g[u].push_back({v, c});
            w[u][v] = min(w[u][v], c);
        }
        int s = test::rand_int(0, n - 1);
        auto sp = bfs_01(g, s);
        auto ref = dijkstra(g, s);
        CHECK_EQ(sp.dist, ref.dist);
        for (int t = 0; t < n; t++) {
            auto p = sp.path(t);
            if (!sp.reachable(t)) {
                CHECK(p.empty());
                continue;
            }
            int len = 0;
            for (int i = 0; i + 1 < (int)p.size(); i++) {
                CHECK(w[p[i]][p[i + 1]] != INT_MAX);
                len += w[p[i]][p[i + 1]];
            }
            CHECK(p.front() == s && len == sp.dist[t]);
        }
    }
    test::pass();
}
