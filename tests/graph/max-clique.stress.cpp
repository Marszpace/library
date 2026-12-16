#include "test-utils.h"
#include "graph/max-clique.h"

using ull = unsigned long long;

bool is_clique(const vector<ull>& adj, const vector<int>& c) {
    for (size_t i = 0; i < c.size(); i++)
        for (size_t j = i + 1; j < c.size(); j++)
            if (!(adj[c[i]] >> c[j] & 1)) return false;
    return is_sorted(c.begin(), c.end()) && adjacent_find(c.begin(), c.end()) == c.end();
}

vector<ull> rand_adj(int n, double p) {
    vector<ull> adj(n, 0);
    for (int u = 0; u < n; u++)
        for (int v = u + 1; v < n; v++)
            if (test::rand_real(0, 1) < p) adj[u] |= 1ULL << v, adj[v] |= 1ULL << u;
    return adj;
}

int main() {
    CHECK(max_clique({}).empty());
    CHECK_EQ(max_clique({0}), vector<int>{0});
    for (long long it = 0; it < test::iters(1500); it++) {
        int n = test::rand_int(1, 14);
        auto adj = rand_adj(n, test::rand_real(0, 1));
        int best = 0;
        for (int s = 0; s < (1 << n); s++) {
            bool ok = true;
            for (int v = 0; v < n && ok; v++)
                if ((s >> v & 1) && ((s & ~adj[v]) & ~(1 << v))) ok = false;
            if (ok) best = max(best, __builtin_popcount(s));
        }
        auto c = max_clique(adj);
        CHECK(is_clique(adj, c));
        CHECK_EQ((int)c.size(), best);
        // MIS of the complement = max clique
        vector<ull> comp(n);
        for (int v = 0; v < n; v++) comp[v] = ~adj[v] & ((1ULL << n) - 1) & ~(1ULL << v);
        auto s = max_independent_set(comp);
        CHECK(is_clique(adj, s));
        CHECK_EQ((int)s.size(), best);
    }
    // n up to 64 (bit 63 included): planted clique must be found, and complete graph
    for (long long it = 0; it < test::iters(40); it++) {
        int n = test::rand_int(50, 64);
        auto adj = rand_adj(n, test::rand_real(0.3, 0.9));
        vector<int> planted;
        for (int v = 0; v < n; v++)
            if (test::rand_int(0, 2) == 0) planted.push_back(v);
        for (int a : planted)
            for (int b : planted)
                if (a != b) adj[a] |= 1ULL << b;
        auto c = max_clique(adj);
        CHECK(is_clique(adj, c));
        CHECK(c.size() >= planted.size());
    }
    vector<ull> full(64);
    for (int v = 0; v < 64; v++) full[v] = ~(1ULL << v);
    CHECK_EQ((int)max_clique(full).size(), 64);
    CHECK_EQ((int)max_independent_set(full).size(), 1);
    CHECK_EQ((int)max_independent_set(vector<ull>(64, 0)).size(), 64);
    test::pass();
}
