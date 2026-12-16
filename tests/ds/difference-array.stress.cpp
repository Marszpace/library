#include "test-utils.h"
#include "ds/difference-array.h"

int main() {
    for (long long it = 0; it < test::iters(3000); it++) {
        int n = test::rand_int(0, 25);
        auto a = test::rand_vec<long long>(n, -50, 50);
        DifferenceArray<long long> d(a);
        auto ref = a;
        int ops = test::rand_int(0, 30);
        for (int k = 0; k < ops; k++) {
            int l = test::rand_int(0, n), r = test::rand_int(l, n);
            long long v = test::rand_int(-1000000000LL, 1000000000LL);
            d.add(l, r, v);
            for (int i = l; i < r; i++) ref[i] += v;
            if (test::rand_int(0, 4) == 0) CHECK_EQ(d.build(), ref);  // build is repeatable
        }
        CHECK_EQ(d.build(), ref);

        int rows = test::rand_int(0, 7), cols = test::rand_int(0, 7);
        DifferenceArray2D<long long> d2(rows, cols);
        vector<vector<long long>> g(rows, vector<long long>(cols, 0));
        for (int k = 0; k < ops; k++) {
            int x1 = test::rand_int(0, rows), x2 = test::rand_int(x1, rows);
            int y1 = test::rand_int(0, cols), y2 = test::rand_int(y1, cols);
            long long v = test::rand_int(-9, 9);
            d2.add(x1, y1, x2, y2, v);
            for (int i = x1; i < x2; i++)
                for (int j = y1; j < y2; j++) g[i][j] += v;
        }
        CHECK_EQ(d2.build(), g);
    }
    test::pass();
}
