#include "test-utils.h"
#include "graph/topological-sort.h"

int main() {
    for (long long it = 0; it < test::iters(5000); it++) {
        int n = test::rand_int(0, 10), m = n ? test::rand_int(0, 20) : 0;
        bool dag = it % 2;
        vector<int> perm(n);
        iota(perm.begin(), perm.end(), 0);
        shuffle(perm.begin(), perm.end(), test::rng());
        vector<pair<int, int>> edges;
        vector<vector<int>> g(n);
        for (int i = 0; i < m; i++) {
            int a = test::rand_int(0, n - 1), b = test::rand_int(0, n - 1);
            if (dag) {
                if (a == b) continue;
                if (a > b) swap(a, b);
                a = perm[a], b = perm[b];
            }
            edges.push_back({a, b});
            g[a].push_back(b);
        }
        auto order = topological_sort(g);
        auto [vs, es] = find_directed_cycle(n, edges);
        bool acyclic = (int)order.size() == n;
        if (dag) CHECK(acyclic);
        CHECK_EQ(es.empty(), acyclic);
        if (acyclic) {
            vector<int> pos(n);
            for (int i = 0; i < n; i++) pos[order[i]] = i;
            for (auto [a, b] : edges) CHECK(pos[a] < pos[b]);
        } else {
            int k = (int)es.size();
            CHECK_EQ((int)vs.size(), k);
            CHECK_EQ(set<int>(es.begin(), es.end()).size(), (size_t)k);
            for (int i = 0; i < k; i++) {
                CHECK(edges[es[i]].first == vs[i] && edges[es[i]].second == vs[(i + 1) % k]);
            }
        }
    }
    test::pass();
}
