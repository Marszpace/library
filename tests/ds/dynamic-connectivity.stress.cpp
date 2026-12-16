#include "test-utils.h"
#include "ds/dynamic-connectivity.h"

int main() {
    for (long long it = 0; it < test::iters(1000); it++) {
        int n = test::rand_int(1, 8), T = test::rand_int(0, 40);
        DynamicConnectivity dc(n, T);
        multiset<pair<int, int>> cur;
        vector<multiset<pair<int, int>>> at(T);  // edges present at each time
        for (int t = 0; t < T; t++) {
            int type = test::rand_int(0, 2);
            if (type == 0) {
                int u = test::rand_int(0, n - 1), v = test::rand_int(0, n - 1);
                dc.insert_edge(t, u, v);
                cur.insert({min(u, v), max(u, v)});
            } else if (type == 1 && !cur.empty()) {
                auto e = *next(cur.begin(), test::rand_int(0, (int)cur.size() - 1));
                if (test::rand_int(0, 1)) dc.erase_edge(t, e.first, e.second);
                else dc.erase_edge(t, e.second, e.first);
                cur.erase(cur.find(e));
            }
            at[t] = cur;
        }
        vector<int> seen(T, 0);
        dc.run([&](int t, const RollbackDSU& d) {
            seen[t]++;
            RollbackDSU ref(n);
            for (auto [u, v] : at[t]) ref.unite(u, v);
            CHECK_EQ(d.count(), ref.count());
            for (int u = 0; u < n; u++)
                for (int v = 0; v < n; v++) CHECK_EQ(d.same(u, v), ref.same(u, v));
        });
        CHECK_EQ(seen, vector<int>(T, 1));
    }
    // Generic use: the set of active numbers at each time, by apply / undo.
    for (long long it = 0; it < test::iters(1000); it++) {
        int T = test::rand_int(0, 30), k = test::rand_int(0, 20);
        OfflineTimeSegTree<int> seg(T);
        vector<long long> expect(T, 0);
        for (int i = 0; i < k; i++) {
            int l = test::rand_int(-2, T + 2), r = test::rand_int(-2, T + 2), x = test::rand_int(1, 100);
            seg.add(l, r, x);
            for (int t = max(l, 0); t < min(r, T); t++) expect[t] += x;
        }
        long long sum = 0;
        vector<int> stk;
        vector<long long> got(T, -1);
        seg.run([&](int x) { sum += x, stk.push_back(x); },
                [&](int x) { CHECK_EQ(stk.back(), x); sum -= x, stk.pop_back(); },
                [&](int t) { got[t] = sum; });
        CHECK_EQ(got, expect);
        CHECK(stk.empty());
    }
    test::pass();
}
