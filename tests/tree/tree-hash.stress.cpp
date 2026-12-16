#include "test-utils.h"
#include "tree/tree-hash.h"

// AHU canonical string of the subtree of v.
string canon(const vector<vector<int>>& adj, int v, int p) {
    vector<string> parts;
    for (int c : adj[v])
        if (c != p) parts.push_back(canon(adj, c, v));
    sort(parts.begin(), parts.end());
    string s = "(";
    for (auto& x : parts) s += x;
    return s + ")";
}

string canon_unrooted(const vector<vector<int>>& adj) {
    string best;
    for (int r = 0; r < (int)adj.size(); r++) {
        string s = canon(adj, r, -1);
        if (r == 0 || s < best) best = s;
    }
    return best;
}

vector<vector<int>> to_adj(int n, const vector<pair<int, int>>& edges) {
    vector<vector<int>> adj(n);
    for (auto [u, v] : edges) adj[u].push_back(v), adj[v].push_back(u);
    return adj;
}

int main() {
    for (long long it = 0; it < test::iters(300); it++) {
        TreeHasher h;
        // Several small trees, some of them relabelled copies of others.
        vector<vector<vector<int>>> trees;
        for (int k = 0; k < 8; k++) {
            int n = test::rand_int(1, 7);
            auto edges = test::rand_tree(n);
            if (k > 0 && test::rand_int(0, 2) == 0) {  // relabel a previous tree
                auto& src = trees[test::rand_int(0, k - 1)];
                n = (int)src.size();
                vector<int> perm(n);
                iota(perm.begin(), perm.end(), 0);
                shuffle(perm.begin(), perm.end(), test::rng());
                edges.clear();
                for (int u = 0; u < n; u++)
                    for (int v : src[u])
                        if (u < v) edges.push_back({perm[u], perm[v]});
            }
            trees.push_back(to_adj(n, edges));
        }
        vector<int> un;
        vector<string> un_ref;
        vector<pair<int, string>> rooted;  // (id, canonical) over all subtrees of all trees
        for (auto& adj : trees) {
            un.push_back(h.unrooted(adj));
            un_ref.push_back(canon_unrooted(adj));
            int root = test::rand_int(0, (int)adj.size() - 1);
            auto id = h.rooted(adj, root);
            vector<int> par((int)adj.size(), -2);
            vector<int> order = {root};
            par[root] = -1;
            for (int i = 0; i < (int)order.size(); i++)
                for (int c : adj[order[i]])
                    if (par[c] == -2) par[c] = order[i], order.push_back(c);
            for (int v = 0; v < (int)adj.size(); v++) rooted.push_back({id[v], canon(adj, v, par[v])});
        }
        for (int i = 0; i < (int)un.size(); i++)
            for (int j = 0; j < (int)un.size(); j++) CHECK_EQ(un[i] == un[j], un_ref[i] == un_ref[j]);
        for (auto& [a, s] : rooted)
            for (auto& [b, t] : rooted) CHECK_EQ(a == b, s == t);
    }
    test::pass();
}
