#include "test-utils.h"
#include "geometry/rotating-calipers.h"

using P = Point<long long>;
using ll = long long;

int main() {
    for (ll it = 0; it < test::iters(5000); it++) {
        ll c = it % 3 == 0 ? 2 : it % 3 == 1 ? 10 : 1000000000;
        int n = test::rand_int(2, it % 4 == 0 ? 5 : 60);
        vector<P> pts(n);
        for (auto& p : pts) p = P(test::rand_int(-c, c), test::rand_int(-c, c));
        if (it % 9 == 0) {  // collinear or all equal
            P o(test::rand_int(-c, c), test::rand_int(-c, c)), v(test::rand_int(-2LL, 2LL), test::rand_int(-2LL, 2LL));
            for (auto& p : pts) p = o + v * test::rand_int(-3LL, 3LL);
        }
        ll best = 0;
        for (auto& p : pts)
            for (auto& q : pts) best = max(best, (p - q).norm2());
        auto [i, j] = farthest_pair(pts);
        CHECK(0 <= i && i < n && 0 <= j && j < n && i != j);
        CHECK_EQ((pts[i] - pts[j]).norm2(), best);

        vector<P> h = convex_hull(pts);
        int k = (int)h.size();
        auto [a, b] = hull_diameter(h);
        CHECK(0 <= a && a < k && 0 <= b && b < k);
        CHECK_EQ((h[a] - h[b]).norm2(), best);
        // width: min over edges of the farthest vertex from that edge's line
        long double want = 0;
        if (k >= 3) {
            want = numeric_limits<long double>::max();
            for (int e = 0; e < k; e++) {
                P u = h[e], v = h[(e + 1) % k];
                ll far = 0;
                for (auto& p : h) far = max(far, (v - u).cross(p - u));
                want = min(want, far / (v - u).abs());
            }
        }
        CHECK(fabsl(hull_width(h) - want) <= 1e-9L * max(1.0L, want));
    }
    CHECK_EQ(hull_diameter(vector<P>{P(5, 5)}), (pair<int, int>{0, 0}));
    CHECK(fabsl(hull_width(vector<P>{P(0, 0), P(4, 0), P(4, 3), P(0, 3)}) - 3) < 1e-12);
    test::pass();
}
