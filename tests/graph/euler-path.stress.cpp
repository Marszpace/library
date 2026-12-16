#include "test-utils.h"
#include "graph/euler-path.h"

// Brute force: does a trail exist (optionally from start)? DFS over edge orders.
bool brute(int n, const vector<pair<int, int>>& edges, bool directed, int start) {
    int m = (int)edges.size();
    if (m == 0) return true;
    vector<char> used(m, false);
    auto dfs = [&](auto&& self, int v, int left) -> bool {
        if (left == 0) return true;
        for (int i = 0; i < m; i++) {
            if (used[i]) continue;
            auto [a, b] = edges[i];
            int to = a == v ? b : (!directed && b == v ? a : -1);
            if (to == -1) continue;
            used[i] = true;
            bool ok = self(self, to, left - 1);
            used[i] = false;
            if (ok) return true;
        }
        return false;
    };
    for (int s = 0; s < n; s++)
        if ((start == -1 || s == start) && dfs(dfs, s, m)) return true;
    return false;
}

int main() {
    for (long long it = 0; it < test::iters(3000); it++) {
        int n = test::rand_int(1, 5), m = test::rand_int(0, 7);
        bool directed = test::rand_int(0, 1);
        vector<pair<int, int>> edges(m);
        for (auto& [u, v] : edges) u = test::rand_int(0, n - 1), v = test::rand_int(0, n - 1);
        int start = test::rand_int(0, 2) ? -1 : test::rand_int(0, n - 1);
        auto t = euler_path(n, edges, directed, start);
        CHECK_EQ(t.has_value(), brute(n, edges, directed, start));
        if (!t) continue;
        CHECK_EQ((int)t->vertices.size(), m + 1);
        CHECK_EQ((int)t->edges.size(), m);
        if (start != -1) CHECK_EQ(t->vertices[0], start);
        vector<int> cnt(m, 0);
        for (int i = 0; i < m; i++) {
            int e = t->edges[i];
            cnt[e]++;
            auto [a, b] = edges[e];
            int x = t->vertices[i], y = t->vertices[i + 1];
            CHECK((a == x && b == y) || (!directed && a == y && b == x));
        }
        CHECK_EQ(cnt, vector<int>(m, 1));
    }
    // Large: a long random circuit, shuffled.
    int n = 1000;
    vector<int> walk = {0};
    for (int i = 0; i < 50000; i++) walk.push_back(test::rand_int(0, n - 1));
    walk.push_back(0);
    vector<pair<int, int>> edges;
    for (int i = 0; i + 1 < (int)walk.size(); i++) edges.push_back({walk[i], walk[i + 1]});
    shuffle(edges.begin(), edges.end(), test::rng());
    for (bool directed : {true, false}) {
        auto t = euler_path(n, edges, directed, 0);
        CHECK(t.has_value());
        CHECK_EQ(t->vertices.front(), 0);
        CHECK_EQ(t->vertices.back(), 0);
    }
    test::pass();
}
