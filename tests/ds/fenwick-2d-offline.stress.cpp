#include "test-utils.h"
#include "ds/fenwick-2d-offline.h"

int main() {
    for (long long it = 0; it < test::iters(1500); it++) {
        int k = test::rand_int(0, 25);
        long long lim = it % 3 == 0 ? (long long)1e18 : 6;
        vector<pair<long long, long long>> pts(k);
        for (auto& [x, y] : pts) x = test::rand_int(-lim, lim), y = test::rand_int(-lim, lim);
        OfflineFenwick2D<long long> f;
        for (auto [x, y] : pts) f.reserve(x, y);
        f.build();
        map<pair<long long, long long>, long long> val;
        for (int q = 0; q < 50; q++) {
            if (k > 0 && test::rand_int(0, 1)) {
                auto [x, y] = pts[test::rand_int(0, k - 1)];
                long long v = test::rand_int(-1000LL, 1000LL);
                f.add(x, y, v), val[{x, y}] += v;
            } else {
                long long x1 = test::rand_int(-lim - 1, lim + 1), x2 = test::rand_int(-lim - 1, lim + 1);
                long long y1 = test::rand_int(-lim - 1, lim + 1), y2 = test::rand_int(-lim - 1, lim + 1);
                if (test::rand_int(0, 1) && k > 0) {  // exact boundaries matter: use point coordinates
                    x1 = pts[test::rand_int(0, k - 1)].first, y2 = pts[test::rand_int(0, k - 1)].second;
                }
                long long s = 0;
                for (auto& [p, v] : val)
                    if (x1 <= p.first && p.first < x2 && y1 <= p.second && p.second < y2) s += v;
                CHECK_EQ(f.sum(x1, y1, x2, y2), s);
            }
        }
    }
    test::pass();
}
