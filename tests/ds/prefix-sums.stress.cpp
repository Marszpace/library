#include "test-utils.h"
#include "ds/prefix-sums.h"

int main() {
    for (long long it = 0; it < test::iters(3000); it++) {
        int n = test::rand_int(0, 20);
        auto a = test::rand_vec<long long>(n, -1e12, 1e12);
        PrefixSum<long long> ps(a);
        for (int l = 0; l <= n; l++) {
            for (int r = l; r <= n; r++) {
                CHECK_EQ(ps.sum(l, r), accumulate(a.begin() + l, a.begin() + r, 0LL));
            }
        }
        int m = test::rand_int(0, 8), rows = test::rand_int(0, 8);
        vector<vector<long long>> g(rows, vector<long long>(m));
        for (auto& row : g) row = test::rand_vec<long long>(m, -100, 100);
        PrefixSum2D<long long> p2(g);
        for (int q = 0; q < 30 && rows > 0; q++) {
            int x1 = test::rand_int(0, rows), x2 = test::rand_int(x1, rows);
            int y1 = test::rand_int(0, m), y2 = test::rand_int(y1, m);
            long long s = 0;
            for (int i = x1; i < x2; i++)
                for (int j = y1; j < y2; j++) s += g[i][j];
            CHECK_EQ(p2.sum(x1, y1, x2, y2), s);
        }
    }
    PrefixSum2D<int> empty(vector<vector<int>>{});
    CHECK_EQ(empty.sum(0, 0, 0, 0), 0);
    test::pass();
}
