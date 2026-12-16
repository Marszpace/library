#include "test-utils.h"
#include "tree/prufer-code.h"

// Naive: repeatedly remove the smallest leaf.
vector<int> naive_encode(int n, const vector<pair<int, int>>& edges) {
    vector<set<int>> adj(n);
    for (auto [u, v] : edges) adj[u].insert(v), adj[v].insert(u);
    vector<int> code;
    for (int k = 0; k < n - 2; k++) {
        int leaf = 0;
        while (adj[leaf].size() != 1) leaf++;
        int v = *adj[leaf].begin();
        code.push_back(v);
        adj[v].erase(leaf), adj[leaf].clear();
    }
    return code;
}

set<pair<int, int>> norm(const vector<pair<int, int>>& edges) {
    set<pair<int, int>> s;
    for (auto [u, v] : edges) s.insert({min(u, v), max(u, v)});
    return s;
}

int main() {
    for (long long it = 0; it < test::iters(5000); it++) {
        int n = test::rand_int(2, 30);
        auto edges = test::rand_tree(n);
        auto code = prufer_encode(n, edges);
        CHECK_EQ(code, naive_encode(n, edges));
        CHECK_EQ(norm(prufer_decode(code)), norm(edges));
        // Random code -> a valid tree that encodes back to it.
        vector<int> rc(n - 2);
        for (auto& x : rc) x = test::rand_int(0, n - 1);
        auto t = prufer_decode(rc);
        CHECK_EQ((int)t.size(), n - 1);
        CHECK_EQ(prufer_encode(n, t), rc);
    }
    // All n^(n-2) codes for n = 5 give distinct trees.
    set<set<pair<int, int>>> trees;
    for (int m = 0; m < 125; m++) trees.insert(norm(prufer_decode({m % 5, m / 5 % 5, m / 25})));
    CHECK_EQ((int)trees.size(), 125);
    test::pass();
}
