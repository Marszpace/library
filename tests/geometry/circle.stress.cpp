#include "test-utils.h"
#include "geometry/circle.h"

using ll = long long;

const long double TOL = 1e-6;
bool near(long double a, long double b) { return fabsl(a - b) <= TOL * max(1.0L, fabsl(b)); }
bool on_circle(const Circle& c, const PointLD& p) { return near((p - c.c).abs(), c.r); }

PointLD rand_pt(ll c) { return PointLD(test::rand_int(-c, c), test::rand_int(-c, c)); }
Circle rand_circle(ll c) { return Circle{rand_pt(c), (long double)test::rand_int(1LL, c)}; }

// area of overlap by integrating the overlap of vertical chords (midpoint rule)
long double brute_overlap(const Circle& a, const Circle& b) {
    long double lo = max(a.c.x - a.r, b.c.x - b.r), hi = min(a.c.x + a.r, b.c.x + b.r);
    if (lo >= hi) return 0;
    int steps = 200000;
    long double h = (hi - lo) / steps, total = 0;
    for (int i = 0; i < steps; i++) {
        long double x = lo + (i + 0.5L) * h;
        long double ha = sqrtl(max(0.0L, a.r * a.r - (x - a.c.x) * (x - a.c.x)));
        long double hb = sqrtl(max(0.0L, b.r * b.r - (x - b.c.x) * (x - b.c.x)));
        long double top = min(a.c.y + ha, b.c.y + hb), bot = max(a.c.y - ha, b.c.y - hb);
        if (top > bot) total += (top - bot) * h;
    }
    return total;
}

int main() {
    for (ll it = 0; it < test::iters(30000); it++) {
        ll c = it % 2 ? 5 : 1000;
        // circle-line: points on both, count by the distance to the line
        Circle ci = rand_circle(c);
        PointLD a = rand_pt(c), b = rand_pt(c);
        if (it % 4 == 0) {  // tangent line: horizontal at distance r
            a = PointLD(ci.c.x - 3, ci.c.y + ci.r), b = PointLD(ci.c.x + 5, ci.c.y + ci.r);
        }
        if (a.x != b.x || a.y != b.y) {
            auto v = circle_line_intersection(ci, a, b);
            long double dist = fabsl((b - a).cross(ci.c - a)) / (b - a).abs();
            int want = dist > ci.r + 1e-7 ? 0 : dist < ci.r - 1e-7 ? 2 : 1;
            if (fabsl(dist - ci.r) > 1e-7 || it % 4 == 0) CHECK_EQ((int)v.size(), want);
            for (auto& p : v) {
                CHECK(on_circle(ci, p));
                CHECK(fabsl((b - a).cross(p - a)) <= TOL * (b - a).abs() * max(1.0L, (long double)c));
            }
        }
        // circle-circle
        Circle c1 = rand_circle(c), c2 = rand_circle(c);
        if (it % 5 == 0) {  // tangent circles (externally or internally) along an axis
            c2.c = c1.c + PointLD(it % 10 == 0 ? c1.r + c2.r : fabsl(c1.r - c2.r), 0);
        }
        long double d = (c2.c - c1.c).abs();
        auto w = circle_circle_intersection(c1, c2);
        if (d == 0) {
            CHECK(w.empty());
        } else {
            bool tangent = near(d, c1.r + c2.r) || near(d, fabsl(c1.r - c2.r));
            int want = tangent ? 1 : (d < c1.r + c2.r && d > fabsl(c1.r - c2.r)) ? 2 : 0;
            CHECK_EQ((int)w.size(), want);
            for (auto& p : w) CHECK(on_circle(c1, p) && on_circle(c2, p));
        }
        // tangents from a point
        PointLD p = rand_pt(c);
        if (it % 6 == 0) p = c1.c + PointLD(0, c1.r);
        auto t = tangents_from_point(c1, p);
        long double dp = (p - c1.c).abs();
        int want_t = near(dp, c1.r) ? 1 : dp < c1.r ? 0 : 2;
        CHECK_EQ((int)t.size(), want_t);
        for (auto& q : t) {
            CHECK(on_circle(c1, q));
            CHECK(fabsl((q - c1.c).dot(p - q)) <= TOL * max(1.0L, c1.r * (p - q).abs()));
        }
        // common tangents: count by configuration; each line touches both circles
        auto ct = common_tangents(c1, c2);
        int want_c;
        if (d == 0) want_c = 0;
        else if (near(d, c1.r + c2.r)) want_c = 3;
        else if (near(d, fabsl(c1.r - c2.r))) want_c = 1;
        else if (d > c1.r + c2.r) want_c = 4;
        else if (d > fabsl(c1.r - c2.r)) want_c = 2;
        else want_c = 0;
        CHECK_EQ((int)ct.size(), want_c);
        for (auto& [u, v] : ct) {
            CHECK(on_circle(c1, u) && on_circle(c2, v));
            PointLD dir = v - u;
            if (dir.abs() < 1e-9) dir = (u - c1.c).perp();  // tangent at the touching point
            CHECK(fabsl((u - c1.c).dot(dir)) <= TOL * max(1.0L, c1.r * dir.abs()));
            CHECK(fabsl((v - c2.c).dot(dir)) <= TOL * max(1.0L, c2.r * dir.abs()));
        }
        // circumcircle
        PointLD x = rand_pt(c), y = rand_pt(c), z = rand_pt(c);
        auto cc = circumcircle(x, y, z);
        CHECK_EQ(cc.has_value(), (y - x).cross(z - x) != 0);
        if (cc) CHECK(on_circle(*cc, x) && on_circle(*cc, y) && on_circle(*cc, z));
    }
    // overlap area against numeric integration
    for (ll it = 0; it < test::iters(300); it++) {
        Circle c1 = rand_circle(20), c2 = rand_circle(20);
        long double got = circle_intersection_area(c1, c2), want = brute_overlap(c1, c2);
        CHECK(fabsl(got - want) <= 1e-4L * max(1.0L, want));
    }
    Circle unit{PointLD(0, 0), 1};
    CHECK(near(circle_intersection_area(unit, unit), M_PIl));
    CHECK(near(circle_intersection_area(unit, Circle{PointLD(2, 0), 1}), 0));
    CHECK(near(circle_intersection_area(unit, Circle{PointLD(0, 0), 3}), M_PIl));
    test::pass();
}
