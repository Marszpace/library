#include "test-utils.h"
#include "flow/general-matching.h"

// brute: f[mask] = maximum matching inside the vertex set mask
int brute_matching(int n, const vector<pair<int, int>>& edges) {
    vector<int> nb(n, 0);
    for (auto [u, v] : edges)
        if (u != v) nb[u] |= 1 << v, nb[v] |= 1 << u;
    vector<int> f(1 << n, 0);
    for (int mask = 1; mask < (1 << n); mask++) {
        int v = __builtin_ctz(mask), rest = mask ^ (1 << v);
        f[mask] = f[rest];
        for (int c = nb[v] & rest; c; c &= c - 1) f[mask] = max(f[mask], 1 + f[rest ^ (c & -c)]);
    }
    return f[(1 << n) - 1];
}

int main() {
    CHECK_EQ(GeneralMatching(0).max_matching(), 0);
    CHECK_EQ(tutte_matching_size(0, {}), 0);
    for (long long it = 0; it < test::iters(3000); it++) {
        int n = test::rand_int(1, 13), m = test::rand_int(0, 30);
        vector<pair<int, int>> edges(m);
        for (auto& [u, v] : edges) u = test::rand_int(0, n - 1), v = test::rand_int(0, n - 1);
        GeneralMatching gm(n);
        for (auto [u, v] : edges) gm.add_edge(u, v);
        int best = brute_matching(n, edges);
        CHECK_EQ(gm.max_matching(), best);
        set<pair<int, int>> es;
        for (auto [u, v] : edges) es.insert({u, v}), es.insert({v, u});
        for (int v = 0; v < n; v++) {
            int u = gm.match[v];
            if (u != -1) CHECK(u != v && gm.match[u] == v && es.count({u, v}));
        }
        CHECK_EQ(tutte_matching_size(n, edges, (unsigned)it), best);
    }
    // bigger graphs: the two algorithms are independent, compare them
    for (long long it = 0; it < test::iters(200); it++) {
        int n = test::rand_int(1, 80), m = test::rand_int(0, 3 * n);
        auto edges = test::rand_graph(n, min(m, n * (n - 1) / 2));
        GeneralMatching gm(n);
        for (auto [u, v] : edges) gm.add_edge(u, v);
        CHECK_EQ(gm.max_matching(), tutte_matching_size(n, edges));
    }
    // odd cycles chained (blossoms inside blossoms): perfect matching on 2k + 1 vertices minus one
    for (int k : {1, 2, 5, 20}) {
        int n = 2 * k + 1;
        GeneralMatching gm(n);
        for (int v = 0; v < n; v++) gm.add_edge(v, (v + 1) % n);
        CHECK_EQ(gm.max_matching(), k);
    }
    test::pass();
}
