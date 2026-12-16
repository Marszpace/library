#include "test-utils.h"
#include "graph/undirected-cycle.h"

int main() {
    for (long long it = 0; it < test::iters(5000); it++) {
        int n = test::rand_int(1, 10);
        vector<pair<int, int>> edges;
        if (it % 3 == 0) {
            edges = test::rand_tree(n);  // forest-ish: a tree, maybe plus one edge
            if (it % 2) edges.push_back({test::rand_int(0, n - 1), test::rand_int(0, n - 1)});
        } else {
            int m = test::rand_int(0, 12);
            for (int i = 0; i < m; i++) edges.push_back({test::rand_int(0, n - 1), test::rand_int(0, n - 1)});
        }
        // cycle exists iff m > n - components
        vector<int> comp(n);
        iota(comp.begin(), comp.end(), 0);
        auto find = [&](auto&& self, int x) -> int { return comp[x] == x ? x : comp[x] = self(self, comp[x]); };
        int comps = n;
        for (auto [u, v] : edges) {
            int a = find(find, u), b = find(find, v);
            if (a != b) comp[a] = b, comps--;
        }
        bool has_cycle = (int)edges.size() > n - comps;
        auto [vs, es] = find_undirected_cycle(n, edges);
        CHECK_EQ(!es.empty(), has_cycle);
        int k = (int)es.size();
        CHECK_EQ((int)vs.size(), k);
        CHECK_EQ(set<int>(vs.begin(), vs.end()).size(), (size_t)k);
        CHECK_EQ(set<int>(es.begin(), es.end()).size(), (size_t)k);
        for (int i = 0; i < k; i++) {
            auto [a, b] = edges[es[i]];
            int x = vs[i], y = vs[(i + 1) % k];
            CHECK((a == x && b == y) || (a == y && b == x));
        }
    }
    test::pass();
}
