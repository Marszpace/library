#include "test-utils.h"
#include "graph/low-link.h"

// Number of connected components after deleting edge skip_e and vertex skip_v.
int components(int n, const vector<pair<int, int>>& edges, int skip_e, int skip_v) {
    vector<int> p(n);
    iota(p.begin(), p.end(), 0);
    auto find = [&](auto&& self, int x) -> int { return p[x] == x ? x : p[x] = self(self, p[x]); };
    int c = n - (skip_v >= 0);
    for (int i = 0; i < (int)edges.size(); i++) {
        auto [u, v] = edges[i];
        if (i == skip_e || u == skip_v || v == skip_v) continue;
        int a = find(find, u), b = find(find, v);
        if (a != b) p[a] = b, c--;
    }
    return c;
}

bool connected_without(int n, const vector<pair<int, int>>& edges, int skip_e, int s, int t) {
    vector<vector<int>> adj(n);
    for (int i = 0; i < (int)edges.size(); i++) {
        if (i == skip_e) continue;
        adj[edges[i].first].push_back(edges[i].second), adj[edges[i].second].push_back(edges[i].first);
    }
    vector<char> vis(n, false);
    vector<int> stk = {s};
    vis[s] = true;
    while (!stk.empty()) {
        int u = stk.back();
        stk.pop_back();
        for (int v : adj[u])
            if (!vis[v]) vis[v] = true, stk.push_back(v);
    }
    return vis[t];
}

int main() {
    for (long long it = 0; it < test::iters(3000); it++) {
        int n = test::rand_int(1, 9), m = test::rand_int(0, 14);
        vector<pair<int, int>> edges;
        if (it % 2) {
            for (auto e : test::rand_tree(n)) edges.push_back(e);
            m = test::rand_int(0, 3);
        }
        for (int i = 0; i < m; i++) edges.push_back({test::rand_int(0, n - 1), test::rand_int(0, n - 1)});
        LowLink ll(n, edges);
        int base = components(n, edges, -1, -1);
        for (int e = 0; e < (int)edges.size(); e++) {
            CHECK_EQ(bool(ll.is_bridge[e]), components(n, edges, e, -1) > base);
        }
        for (int v = 0; v < n; v++) {
            // removing v (and its edges) leaves more components than before, ignoring v itself
            CHECK_EQ(bool(ll.is_articulation[v]), components(n, edges, -1, v) > base);
        }
        auto [k, comp] = ll.two_edge_components();
        CHECK_EQ(*max_element(comp.begin(), comp.end()) + 1, k);
        for (int u = 0; u < n; u++) {
            for (int v = u + 1; v < n; v++) {
                bool same = connected_without(n, edges, -1, u, v);
                for (int e = 0; e < (int)edges.size() && same; e++) same = connected_without(n, edges, e, u, v);
                CHECK_EQ(comp[u] == comp[v], same);
            }
        }
    }
    test::pass();
}
