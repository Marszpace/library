#include "test-utils.h"
#include "graph/count-cycles-3-4.h"

int main() {
    CHECK_EQ(count_triangles(0, {}), 0LL);
    CHECK_EQ(count_four_cycles(1, {}), 0LL);
    for (long long it = 0; it < test::iters(1500); it++) {
        int n = test::rand_int(1, 11);
        int m = test::rand_int(0, n * (n - 1) / 2);
        auto edges = test::rand_graph(n, m);
        vector<vector<char>> a(n, vector<char>(n, 0));
        for (auto [u, v] : edges) a[u][v] = a[v][u] = 1;
        set<array<int, 3>> tri;
        for (int x = 0; x < n; x++)
            for (int y = x + 1; y < n; y++)
                for (int z = y + 1; z < n; z++)
                    if (a[x][y] && a[y][z] && a[x][z]) tri.insert({x, y, z});
        // 4-cycles: ordered (x, y, z, w) closed walks of distinct vertices, / 8
        long long quad = 0;
        for (int x = 0; x < n; x++)
            for (int y = 0; y < n; y++)
                for (int z = 0; z < n; z++)
                    for (int w = 0; w < n; w++)
                        if (x != z && y != w && a[x][y] && a[y][z] && a[z][w] && a[w][x]) quad++;
        set<array<int, 3>> got;
        long long calls = 0;
        enumerate_triangles(n, edges, [&](int x, int y, int z) {
            array<int, 3> t{x, y, z};
            sort(t.begin(), t.end());
            got.insert(t), calls++;
        });
        CHECK_EQ(got, tri);
        CHECK_EQ(calls, (long long)tri.size());
        CHECK_EQ(count_triangles(n, edges), (long long)tri.size());
        CHECK_EQ(count_four_cycles(n, edges), quad / 8);
    }
    // complete graph K_n: C(n,3) triangles, 3 C(n,4) 4-cycles
    int n = 60;
    vector<pair<int, int>> k;
    for (int u = 0; u < n; u++)
        for (int v = u + 1; v < n; v++) k.push_back({u, v});
    CHECK_EQ(count_triangles(n, k), 60LL * 59 * 58 / 6);
    CHECK_EQ(count_four_cycles(n, k), 3LL * 60 * 59 * 58 * 57 / 24);
    test::pass();
}
