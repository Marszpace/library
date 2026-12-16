#include "test-utils.h"
#include "tree/centroid-decomposition.h"

int main() {
    for (long long it = 0; it < test::iters(2000); it++) {
        int n = test::rand_int(1, 40);
        auto edges = test::rand_tree(n);
        vector<vector<int>> adj(n);
        for (auto [u, v] : edges) adj[u].push_back(v), adj[v].push_back(u);
        // all-pairs distances by BFS, for the distance-count usage check
        vector<vector<int>> d(n, vector<int>(n, -1));
        for (int s = 0; s < n; s++) {
            vector<int> q = {s};
            d[s][s] = 0;
            for (int i = 0; i < (int)q.size(); i++)
                for (int v : adj[q[i]])
                    if (d[s][v] == -1) d[s][v] = d[s][q[i]] + 1, q.push_back(v);
        }
        vector<long long> expect(n, 0), got(n, 0);
        for (int u = 0; u < n; u++)
            for (int v = u + 1; v < n; v++) expect[d[u][v]]++;
        vector<int> calls(n, 0);
        CentroidDecomposition cd(adj, [&](int c, const vector<char>& removed) {
            calls[c]++;
            CHECK(removed[c]);
            // component sizes on each side of c are <= half of the component
            int total = 1;
            vector<vector<int>> parts;
            for (int v : adj[c]) {
                if (removed[v]) continue;
                vector<int> part = {v}, par = {c};
                for (int i = 0; i < (int)part.size(); i++)
                    for (int w : adj[part[i]])
                        if (w != par[i] && !removed[w]) part.push_back(w), par.push_back(part[i]);
                total += (int)part.size();
                parts.push_back(part);
            }
            for (auto& p : parts) CHECK(2 * (int)p.size() <= total);
            // count pairs through c: pairs (c, x) and pairs across different parts
            vector<int> all;
            for (auto& p : parts) {
                for (int x : p) got[d[c][x]]++;
                for (int x : p)
                    for (int y : all) got[d[x][y]]++;
                all.insert(all.end(), p.begin(), p.end());
            }
        });
        CHECK(count(calls.begin(), calls.end(), 1) == n);
        CHECK_EQ(got, expect);
        int roots = 0;
        for (int v = 0; v < n; v++) {
            if (cd.parent[v] == -1) {
                roots++;
                CHECK_EQ(cd.root, v);
                CHECK_EQ(cd.level[v], 0);
            } else {
                CHECK_EQ(cd.level[v], cd.level[cd.parent[v]] + 1);
            }
            CHECK((1 << cd.level[v]) <= n);
        }
        CHECK_EQ(roots, 1);
    }
    test::pass();
}
