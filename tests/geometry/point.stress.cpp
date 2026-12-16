#include "test-utils.h"
#include "geometry/point.h"

using P = Point<long long>;

int main() {
    // polar_cmp vs atan2 on small integer points (distinct angles differ by far more than
    // long double error), including the axes and the origin
    for (long long it = 0; it < test::iters(3000); it++) {
        int n = test::rand_int(0, 30), c = it % 2 ? 2 : 50;
        vector<P> v(n);
        for (auto& p : v) p = P(test::rand_int(-c, c), test::rand_int(-c, c));
        sort(v.begin(), v.end(), polar_cmp<long long>);
        auto ang = [](const P& p) {
            if (p.x == 0 && p.y == 0) return 0.0L;
            return p.arg();  // atan2(0, negative) = pi
        };
        for (int i = 0; i + 1 < n; i++) {
            long double a = ang(v[i]), b = ang(v[i + 1]);
            CHECK(a <= b + 1e-12);
            CHECK_EQ(polar_cmp(v[i + 1], v[i]), false);
            if (b - a > 1e-12) CHECK(polar_cmp(v[i], v[i + 1]));
        }
    }
    CHECK(polar_cmp(P(1, -1), P(1, 0)) && polar_cmp(P(1, 0), P(0, 1)) && polar_cmp(P(0, 1), P(-1, 0)));
    CHECK(polar_cmp(P(-1, -1), P(1, -1)) && !polar_cmp(P(0, 0), P(5, 0)) && !polar_cmp(P(5, 0), P(0, 0)));
    // extremes: no overflow at |coordinate| = 1e9
    long long M = 1000000000;
    CHECK(polar_cmp(P(M, M - 1), P(M - 1, M)));
    CHECK_EQ(orientation(P(-M, -M), P(M, M - 1), P(M - 1, M)), 1);
    CHECK_EQ(orientation(P(-M, -M), P(M, M), P(0, 0)), 0);
    // arithmetic
    P a(1, 2), b(3, -1);
    CHECK((a + b == P(4, 1)) && (a - b == P(-2, 3)) && (a * 3 == P(3, 6)) && (-a == P(-1, -2)));
    CHECK_EQ(a.dot(b), 1LL);
    CHECK_EQ(a.cross(b), -7LL);
    CHECK_EQ(a.norm2(), 5LL);
    CHECK(a.perp() == P(-2, 1));
    CHECK(P(1, 5) < P(2, 0) && P(1, 0) < P(1, 5) && !(P(1, 5) < P(1, 5)));
    // floating: eps-aware equality and rotation
    using Q = Point<long double>;
    Q q = Q(1, 0).rotate(acosl(-1) / 2);
    CHECK(q == Q(0, 1));
    CHECK_EQ(sgn(1e-12L), 0);
    CHECK_EQ(orientation(Q(0, 0), Q(1, 1), Q(2, 2 + 1e-12L)), 0);
    CHECK(fabsl(Q(3, 4).abs() - 5) < 1e-15);
    test::pass();
}
