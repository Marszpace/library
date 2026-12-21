#include <bits/stdc++.h>
using namespace std;
#include "math/modint.h"
#include "math/matrix-tree-theorem.h"
#include "test-utils.h"

using mint = Mint<998244353>;

int find_root(vector<int>& p, int x) { return p[x] == x ? x : p[x] = find_root(p, p[x]); }

long long brute_undirected(int n, const vector<pair<int, int>>& e) {
    int m = (int)e.size();
    long long cnt = 0;
    for (int mask = 0; mask < (1 << m); mask++) {
        if (__builtin_popcount(mask) != n - 1) continue;
        vector<int> p(n);
        iota(p.begin(), p.end(), 0);
        bool ok = true;
        for (int i = 0; i < m && ok; i++) {
            if (!(mask >> i & 1)) continue;
            int a = find_root(p, e[i].first), b = find_root(p, e[i].second);
            if (a == b) ok = false;
            else p[a] = b;
        }
        cnt += ok;
    }
    return cnt;
}

// Every non-root vertex picks one incoming edge; valid iff following parents reaches root.
long long brute_directed(int n, const vector<pair<int, int>>& e, int root) {
    vector<vector<int>> in(n);
    for (auto [u, v] : e)
        if (u != v) in[v].push_back(u);
    vector<int> verts;
    for (int v = 0; v < n; v++)
        if (v != root) verts.push_back(v);
    long long cnt = 0;
    vector<int> parent(n, -1), choice(verts.size(), 0);
    function<void(size_t)> rec = [&](size_t i) {
        if (i == verts.size()) {
            for (int v : verts) {
                int x = v, steps = 0;
                while (x != root && steps <= n) x = parent[x], steps++;
                if (x != root) return;
            }
            cnt++;
            return;
        }
        for (int u : in[verts[i]]) parent[verts[i]] = u, rec(i + 1);
    };
    rec(0);
    return cnt;
}

int main() {
    for (int it = 0; it < test::iters(3000); it++) {
        int n = (int)test::rand_int(1, 6), m = (int)test::rand_int(0, 12);
        vector<pair<int, int>> e(m);
        for (auto& [u, v] : e) u = (int)test::rand_int(0, n - 1), v = (int)test::rand_int(0, n - 1);
        CHECK_EQ(count_spanning_trees<mint>(n, e), mint(brute_undirected(n, e)));
        int root = (int)test::rand_int(0, n - 1);
        CHECK_EQ(count_arborescences<mint>(n, e, root), mint(brute_directed(n, e, root)));
    }
    // Cayley: K_n has n^(n-2) spanning trees; complete digraph has n^(n-2) out-trees per root
    for (int n = 1; n <= 30; n++) {
        vector<pair<int, int>> und, dir;
        for (int u = 0; u < n; u++)
            for (int v = 0; v < n; v++) {
                if (u < v) und.push_back({u, v});
                if (u != v) dir.push_back({u, v});
            }
        mint want = n == 1 ? mint(1) : mint(n).pow(n - 2);
        CHECK_EQ(count_spanning_trees<mint>(n, und), want);
        CHECK_EQ(count_arborescences<mint>(n, dir, n / 2), want);
    }
    test::pass();
}
