#include "test-utils.h"
#include "geometry/minkowski-sum.h"
#include "geometry/convex-hull.h"

using ll = long long;
using P = Point<ll>;

vector<P> start_at_min(vector<P> v) {
    if (!v.empty()) rotate(v.begin(), min_element(v.begin(), v.end()), v.end());
    return v;
}

int main() {
    for (ll it = 0; it < test::iters(20000); it++) {
        ll c = it % 3 == 0 ? 2 : it % 3 == 1 ? 10 : 1000000000;
        auto hull = [&] {
            int n = test::rand_int(1, it % 4 == 0 ? 3 : 20);
            vector<P> pts(n);
            for (auto& p : pts) p = P(test::rand_int(-c, c), test::rand_int(-c, c));
            if (test::rand_int(0, 6) == 0) {  // collinear: a segment
                P v(test::rand_int(-2LL, 2LL), test::rand_int(-2LL, 2LL));
                for (auto& p : pts) p = v * test::rand_int(-4LL, 4LL);
            }
            auto h = convex_hull(pts);
            rotate(h.begin(), h.begin() + test::rand_int(0, (int)h.size() - 1), h.end());
            return h;
        };
        vector<P> p = hull(), q = hull();
        vector<P> sums;
        for (auto& a : p)
            for (auto& b : q) sums.push_back(a + b);
        vector<P> got = minkowski_sum(p, q), want = convex_hull(sums);
        // starts at the lowest vertex
        P low = *min_element(want.begin(), want.end(), [](P a, P b) { return a.y != b.y ? a.y < b.y : a.x < b.x; });
        CHECK(got[0] == low);
        CHECK_EQ(start_at_min(got), want);
    }
    CHECK(minkowski_sum(vector<P>{}, vector<P>{P(1, 1)}).empty());
    test::pass();
}
