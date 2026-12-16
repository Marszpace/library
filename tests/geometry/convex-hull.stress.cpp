#include "test-utils.h"
#include "geometry/convex-hull.h"

using P = Point<long long>;

void check_hull(const vector<P>& pts) {
    auto h = convex_hull(pts);
    set<P> in(pts.begin(), pts.end());
    for (auto& p : h) CHECK(in.count(p));
    CHECK_EQ(set<P>(h.begin(), h.end()).size(), h.size());
    if (in.empty()) {
        CHECK(h.empty());
        return;
    }
    if (in.size() == 1) {
        CHECK_EQ(h.size(), (size_t)1);
        return;
    }
    // all collinear: exactly the two extreme points
    bool collinear = true;
    P a = *in.begin(), b = *in.rbegin();
    for (auto& p : in) collinear = collinear && orientation(a, b, p) == 0;
    if (collinear) {
        CHECK_EQ(set<P>(h.begin(), h.end()), (set<P>{a, b}));
        return;
    }
    int k = (int)h.size();
    CHECK(k >= 3);
    CHECK(h[0] == *min_element(h.begin(), h.end()));
    for (int i = 0; i < k; i++) {
        // strictly convex, counterclockwise (no redundant vertices)
        CHECK_EQ(orientation(h[i], h[(i + 1) % k], h[(i + 2) % k]), 1);
        // every input point is inside or on this edge's left side
        for (auto& p : in) CHECK(orientation(h[i], h[(i + 1) % k], p) >= 0);
    }
}

int main() {
    for (long long it = 0; it < test::iters(5000); it++) {
        int n = test::rand_int(0, 25);
        long long c = it % 3 == 0 ? 2 : it % 3 == 1 ? 20 : 1000000000;
        vector<P> pts(n);
        for (auto& p : pts) p = P(test::rand_int(-c, c), test::rand_int(-c, c));
        if (it % 7 == 0 && n > 0) {  // collinear input
            long long dx = test::rand_int(-3, 3), dy = test::rand_int(-3, 3);
            for (auto& p : pts) {
                long long t = test::rand_int(-5, 5);
                p = P(dx * t, dy * t);
            }
        }
        check_hull(pts);
    }
    // points on a circle-ish grid with many collinear boundary points
    vector<P> sq;
    for (int x = 0; x <= 10; x++)
        for (int y = 0; y <= 10; y++) sq.push_back(P(x, y));
    auto h = convex_hull(sq);
    CHECK_EQ(h, (vector<P>{P(0, 0), P(10, 0), P(10, 10), P(0, 10)}));
    test::pass();
}
