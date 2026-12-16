#include "test-utils.h"
#include "graph/scc.h"

int main() {
    for (long long it = 0; it < test::iters(5000); it++) {
        int n = test::rand_int(0, 10), m = n ? test::rand_int(0, 25) : 0;
        vector<vector<int>> g(n);
        vector<vector<char>> reach(n, vector<char>(n, false));
        for (int i = 0; i < n; i++) reach[i][i] = true;
        for (int i = 0; i < m; i++) {
            int u = test::rand_int(0, n - 1), v = test::rand_int(0, n - 1);
            g[u].push_back(v), reach[u][v] = true;
        }
        for (int k = 0; k < n; k++)
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++) reach[i][j] |= reach[i][k] && reach[k][j];
        SCC scc(g);
        for (int u = 0; u < n; u++) {
            CHECK(0 <= scc.comp[u] && scc.comp[u] < scc.count);
            for (int v = 0; v < n; v++) CHECK_EQ(scc.comp[u] == scc.comp[v], reach[u][v] && reach[v][u]);
            for (int v : g[u]) CHECK(scc.comp[u] <= scc.comp[v]);
        }
        auto groups = scc.groups();
        int total = 0;
        for (auto& gr : groups) {
            CHECK(!gr.empty());
            total += (int)gr.size();
        }
        CHECK_EQ(total, n);
        auto dag = scc.dag(g);
        set<pair<int, int>> expect;
        for (int u = 0; u < n; u++)
            for (int v : g[u])
                if (scc.comp[u] != scc.comp[v]) expect.insert({scc.comp[u], scc.comp[v]});
        set<pair<int, int>> got;
        for (int c = 0; c < scc.count; c++) {
            CHECK(is_sorted(dag[c].begin(), dag[c].end()));
            for (int d : dag[c]) CHECK(got.insert({c, d}).second);
        }
        CHECK(got == expect);
    }
    test::pass();
}
