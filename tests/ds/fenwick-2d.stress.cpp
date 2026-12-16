#include "test-utils.h"
#include "ds/fenwick-2d.h"

int main() {
    for (long long it = 0; it < test::iters(1500); it++) {
        int n = test::rand_int(0, 8), m = test::rand_int(0, 8);
        Fenwick2D<long long> f(n, m);
        RangeFenwick2D<long long> g(n, m);
        vector<vector<long long>> a(n, vector<long long>(m, 0)), b = a;
        auto rect = [&](const vector<vector<long long>>& v, int x1, int y1, int x2, int y2) {
            long long s = 0;
            for (int i = x1; i < x2; i++)
                for (int j = y1; j < y2; j++) s += v[i][j];
            return s;
        };
        for (int k = 0; k < 50; k++) {
            int x1 = test::rand_int(0, n), x2 = test::rand_int(x1, n);
            int y1 = test::rand_int(0, m), y2 = test::rand_int(y1, m);
            long long v = test::rand_int(-1000LL, 1000LL);
            int type = test::rand_int(0, 3);
            if (type == 0 && n > 0 && m > 0) {
                int x = test::rand_int(0, n - 1), y = test::rand_int(0, m - 1);
                f.add(x, y, v), a[x][y] += v;
            } else if (type == 1) {
                g.add(x1, y1, x2, y2, v);
                for (int i = x1; i < x2; i++)
                    for (int j = y1; j < y2; j++) b[i][j] += v;
            } else {
                CHECK_EQ(f.sum(x1, y1, x2, y2), rect(a, x1, y1, x2, y2));
                CHECK_EQ(g.sum(x1, y1, x2, y2), rect(b, x1, y1, x2, y2));
            }
        }
    }
    test::pass();
}
