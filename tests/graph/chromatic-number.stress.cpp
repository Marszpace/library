#include "test-utils.h"
#include "graph/chromatic-number.h"

// brute: f[S] = fewest independent sets partitioning S, O(3^n)
int brute_chromatic(int n, const vector<pair<int, int>>& edges) {
    vector<int> nb(n, 0);
    for (auto [u, v] : edges) nb[u] |= 1 << v, nb[v] |= 1 << u;
    int full = 1 << n;
    vector<char> indep(full, 1);
    for (int s = 0; s < full; s++)
        for (int v = 0; v < n; v++)
            if ((s >> v & 1) && (nb[v] & s)) indep[s] = 0;
    vector<int> f(full, INT_MAX);
    f[0] = 0;
    for (int s = 1; s < full; s++) {
        int low = s & -s;
        for (int t = s; t > 0; t = (t - 1) & s)
            if ((t & low) && indep[t]) f[s] = min(f[s], f[s ^ t] + 1);
    }
    return f[full - 1];
}

int main() {
    CHECK_EQ(chromatic_number({}), 0);
    CHECK_EQ(chromatic_number({{}}), 1);
    for (long long it = 0; it < test::iters(1500); it++) {
        int n = test::rand_int(1, it % 10 == 0 ? 12 : 8);
        int m = test::rand_int(0, n * (n - 1) / 2);
        auto edges = test::rand_graph(n, m);
        vector<vector<int>> adj(n);
        for (auto [u, v] : edges) adj[u].push_back(v), adj[v].push_back(u);
        CHECK_EQ(chromatic_number(adj), brute_chromatic(n, edges));
    }
    // known values: complete graph, odd cycle, empty graph, n = 20
    for (int n : {1, 5, 13, 20}) {
        vector<vector<int>> k(n), c(n), e(n);
        for (int u = 0; u < n; u++)
            for (int v = 0; v < n; v++)
                if (u != v) k[u].push_back(v);
        for (int u = 0; u < n && n >= 3; u++) c[u].push_back((u + 1) % n), c[(u + 1) % n].push_back(u);
        CHECK_EQ(chromatic_number(k), n);
        CHECK_EQ(chromatic_number(e), 1);
        if (n >= 3) CHECK_EQ(chromatic_number(c), n % 2 ? 3 : 2);
    }
    test::pass();
}
