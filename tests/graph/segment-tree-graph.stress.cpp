#include "test-utils.h"
#include "graph/segment-tree-graph.h"

using ll = long long;

int main() {
    const ll INF = LLONG_MAX;
    for (long long it = 0; it < test::iters(3000); it++) {
        int n = test::rand_int(1, 12), q = test::rand_int(0, 12);
        SegTreeGraph<ll> sg(n);
        vector<vector<ll>> w(n, vector<ll>(n, INF));
        for (int i = 0; i < q; i++) {
            ll c = test::rand_int(0LL, 20LL);
            if (test::rand_int(0, 3) == 0) {
                int u = test::rand_int(0, n - 1), v = test::rand_int(0, n - 1);
                sg.add_edge(u, v, c);
                w[u][v] = min(w[u][v], c);
                continue;
            }
            int l1 = test::rand_int(0, n), r1 = test::rand_int(0, n);
            int l2 = test::rand_int(0, n), r2 = test::rand_int(0, n);
            if (l1 > r1) swap(l1, r1);
            if (l2 > r2) swap(l2, r2);
            sg.add_range_edge(l1, r1, l2, r2, c);
            for (int u = l1; u < r1; u++)
                for (int v = l2; v < r2; v++) w[u][v] = min(w[u][v], c);
        }
        int s = test::rand_int(0, n - 1);
        // brute: O(n^2) Dijkstra on the expanded graph
        vector<ll> d(n, INF);
        vector<char> done(n, 0);
        d[s] = 0;
        for (int step = 0; step < n; step++) {
            int u = -1;
            for (int v = 0; v < n; v++)
                if (!done[v] && d[v] != INF && (u == -1 || d[v] < d[u])) u = v;
            if (u == -1) break;
            done[u] = 1;
            for (int v = 0; v < n; v++)
                if (w[u][v] != INF) d[v] = min(d[v], d[u] + w[u][v]);
        }
        CHECK_EQ(sg.dijkstra(s), d);
    }
    test::pass();
}
