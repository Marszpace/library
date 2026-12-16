#include "test-utils.h"
#include "graph/biconnected-components.h"

int main() {
    for (long long it = 0; it < test::iters(3000); it++) {
        int n = test::rand_int(1, 7), m = test::rand_int(0, 9);
        vector<pair<int, int>> edges;
        for (int i = 0; i < m; i++) edges.push_back({test::rand_int(0, n - 1), test::rand_int(0, n - 1)});
        // brute: edges are in the same block iff some simple cycle contains both; find simple
        // cycles as edge subsets that are connected with all degrees 2 (no self-loops)
        vector<int> grp(m);
        iota(grp.begin(), grp.end(), 0);
        auto find = [&](auto&& self, int x) -> int { return grp[x] == x ? x : grp[x] = self(self, grp[x]); };
        for (int mask = 1; mask < (1 << m); mask++) {
            vector<int> deg(n, 0), ids;
            bool ok = true;
            for (int i = 0; i < m; i++) {
                if (!(mask >> i & 1)) continue;
                auto [u, v] = edges[i];
                if (u == v) ok = false;
                deg[u]++, deg[v]++, ids.push_back(i);
            }
            for (int v = 0; v < n && ok; v++) ok = deg[v] == 0 || deg[v] == 2;
            if (!ok) continue;
            // connected: walk from the first edge's endpoint over chosen edges
            set<int> verts;
            for (int i : ids) verts.insert(edges[i].first), verts.insert(edges[i].second);
            set<int> vis = {*verts.begin()};
            bool grow = true;
            while (grow) {
                grow = false;
                for (int i : ids) {
                    auto [u, v] = edges[i];
                    if (vis.count(u) != vis.count(v)) vis.insert(u), vis.insert(v), grow = true;
                }
            }
            if (vis != verts) continue;
            for (int i : ids) grp[find(find, i)] = find(find, ids[0]);
        }
        BiconnectedComponents bc(n, edges);
        for (int a = 0; a < m; a++) {
            bool loop_a = edges[a].first == edges[a].second;
            CHECK_EQ(bc.edge_comp[a] == -1, loop_a);
            for (int b = 0; b < m; b++) {
                if (loop_a || edges[b].first == edges[b].second) continue;
                CHECK_EQ(bc.edge_comp[a] == bc.edge_comp[b], find(find, a) == find(find, b));
            }
        }
        // vertex sets: endpoints of the block's edges, or a single isolated vertex
        vector<int> blocks_of(n, 0);
        for (int i = 0; i < (int)bc.comps.size(); i++) {
            set<int> expect;
            for (int e : bc.comp_edges[i]) {
                CHECK_EQ(bc.edge_comp[e], i);
                expect.insert(edges[e].first), expect.insert(edges[e].second);
            }
            set<int> got(bc.comps[i].begin(), bc.comps[i].end());
            CHECK_EQ(got.size(), bc.comps[i].size());
            if (bc.comp_edges[i].empty()) CHECK_EQ(got.size(), (size_t)1);
            else CHECK(got == expect);
            for (int v : got) blocks_of[v]++;
        }
        for (int v = 0; v < n; v++) {
            CHECK(blocks_of[v] >= 1);
            CHECK_EQ(bool(bc.is_articulation[v]), blocks_of[v] >= 2);
        }
        auto t = bc.block_cut_tree();
        CHECK_EQ(t.size(), n + bc.comps.size());
    }
    test::pass();
}
