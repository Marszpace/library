#include "test-utils.h"
#include "ds/dsu-rollback.h"

// Naive reference: connectivity from the list of currently applied edges.
bool connected(int n, const vector<pair<int, int>>& edges, int a, int b) {
    vector<int> lab(n);
    iota(lab.begin(), lab.end(), 0);
    for (auto [u, v] : edges) {
        int lu = lab[u], lv = lab[v];
        for (int& x : lab)
            if (x == lv) x = lu;
    }
    return lab[a] == lab[b];
}

int main() {
    for (long long it = 0; it < test::iters(2000); it++) {
        int n = test::rand_int(1, 15);
        RollbackDSU d(n);
        vector<pair<int, int>> edges;      // all edges given to unite since the start
        vector<pair<int, int>> snaps;      // (dsu time, edges.size()) at each snapshot
        int ops = test::rand_int(0, 60);
        for (int k = 0; k < ops; k++) {
            int type = test::rand_int(0, 4);
            int a = test::rand_int(0, n - 1), b = test::rand_int(0, n - 1);
            if (type <= 1) {
                bool merged = !connected(n, edges, a, b);
                CHECK_EQ(d.unite(a, b), merged);
                edges.push_back({a, b});
            } else if (type == 2) {
                snaps.push_back({d.time(), (int)edges.size()});
            } else if (type == 3 && !snaps.empty()) {
                int i = test::rand_int(0, (int)snaps.size() - 1);
                d.rollback(snaps[i].first);
                edges.resize(snaps[i].second);
                snaps.resize(i);  // later snapshots are no longer valid
            } else {
                CHECK_EQ(d.same(a, b), connected(n, edges, a, b));
                int sz = 0;
                for (int x = 0; x < n; x++) sz += connected(n, edges, a, x);
                CHECK_EQ(d.size(a), sz);
            }
            int comps = 0;
            for (int x = 0; x < n; x++) {
                bool first = true;
                for (int y = 0; y < x; y++) first &= !connected(n, edges, x, y);
                comps += first;
            }
            CHECK_EQ(d.count(), comps);
        }
    }
    test::pass();
}
