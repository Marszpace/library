#include "test-utils.h"
#include "geometry/polygon.h"
#include "geometry/convex-hull.h"

using P = Point<long long>;
using ll = long long;

// random star-shaped polygon around the origin (counterclockwise, origin strictly inside)
vector<P> star_polygon(int n, ll c) {
    while (true) {
        vector<P> pts;
        for (int i = 0; i < n; i++) {
            P p(test::rand_int(-c, c), test::rand_int(-c, c));
            if (p != P(0, 0)) pts.push_back(p);
        }
        sort(pts.begin(), pts.end(), polar_cmp<ll>);
        vector<P> poly;
        for (auto& p : pts)  // keep one point per direction
            if (poly.empty() || poly.back().cross(p) != 0 || poly.back().dot(p) < 0) poly.push_back(p);
        if (poly.size() >= 2 && poly[0].cross(poly.back()) == 0 && poly[0].dot(poly.back()) > 0) poly.pop_back();
        int k = (int)poly.size();
        bool ok = k >= 3;
        for (int i = 0; i < k && ok; i++) ok = poly[i].cross(poly[(i + 1) % k]) > 0;
        if (ok) return poly;
    }
}

bool brute_on_boundary(const vector<P>& poly, P p) {
    int n = (int)poly.size();
    for (int i = 0; i < n; i++) {
        P a = poly[i], b = poly[(i + 1) % n];
        if ((b - a).cross(p - a) == 0 && min(a.x, b.x) <= p.x && p.x <= max(a.x, b.x) && min(a.y, b.y) <= p.y &&
            p.y <= max(a.y, b.y))
            return true;
    }
    return false;
}

int brute_locate(const vector<P>& poly, P p) {
    if (brute_on_boundary(poly, p)) return 0;
    long double total = 0;  // winding angle
    int n = (int)poly.size();
    for (int i = 0; i < n; i++) {
        P a = poly[i] - p, b = poly[(i + 1) % n] - p;
        total += atan2l((long double)a.cross(b), (long double)a.dot(b));
    }
    return fabsl(total) > 1 ? 1 : -1;
}

long double area_ld(const vector<PointLD>& poly) {
    long double a = 0;
    for (size_t i = 0; i < poly.size(); i++) a += poly[i].cross(poly[(i + 1) % poly.size()]);
    return a / 2;
}

int main() {
    for (ll it = 0; it < test::iters(4000); it++) {
        ll c = it % 3 == 0 ? 3 : it % 3 == 1 ? 10 : 1000000;
        int n = test::rand_int(3, 14);
        vector<P> poly = star_polygon(n, c);
        if (it % 2) reverse(poly.begin(), poly.end());
        if (it % 4 == 1) rotate(poly.begin(), poly.begin() + test::rand_int(0, (int)poly.size() - 1), poly.end());
        int k = (int)poly.size();

        // area: trapezoid formula as the brute
        ll trap = 0;
        for (int i = 0; i < k; i++) trap -= (poly[(i + 1) % k].x - poly[i].x) * (poly[(i + 1) % k].y + poly[i].y);
        CHECK_EQ(polygon_area2(poly), trap);
        CHECK_EQ(polygon_area2(poly) > 0, it % 2 == 0);

        // centroid: triangle fan from poly[0]
        PointLD acc(0, 0);
        long double tot = 0;
        for (int i = 1; i + 1 < k; i++) {
            long double w = (long double)(poly[i] - poly[0]).cross(poly[i + 1] - poly[0]);
            acc = acc + to_real(poly[0] + poly[i] + poly[i + 1]) * (w / 3);
            tot += w;
        }
        PointLD g = polygon_centroid(poly), want = acc / tot;
        CHECK(fabsl(g.x - want.x) <= 1e-6L * max(1.0L, (long double)c));
        CHECK(fabsl(g.y - want.y) <= 1e-6L * max(1.0L, (long double)c));

        for (int q = 0; q < 30; q++) {
            P p(test::rand_int(-c - 1, c + 1), test::rand_int(-c - 1, c + 1));
            if (q < 5) p = poly[test::rand_int(0, k - 1)];
            if (q >= 5 && q < 8 && c <= 10) {  // a lattice point on an edge, if any
                P a = poly[q % k], b = poly[(q + 1) % k];
                ll gg = gcd(abs(b.x - a.x), abs(b.y - a.y));
                P step = (b - a) / gg;
                p = a + step * test::rand_int(0LL, gg);
            }
            CHECK_EQ(point_in_polygon(poly, p), brute_locate(poly, p));
        }

        // cut: both sides' areas add up, every output point is on its side
        for (int q = 0; q < 5; q++) {
            P a(test::rand_int(-c, c), test::rand_int(-c, c)), b(test::rand_int(-c, c), test::rand_int(-c, c));
            if (q == 0) a = poly[0], b = poly[k / 2];
            if (a == b) continue;
            auto left = polygon_cut(poly, a, b), right = polygon_cut(poly, b, a);
            long double whole = fabsl((long double)polygon_area2(poly)) / 2;
            CHECK(fabsl(fabsl(area_ld(left)) + fabsl(area_ld(right)) - whole) <= 1e-6L * max(1.0L, whole));
            long double tol = 1e-6L * (b - a).abs() * max(1.0L, (long double)c);
            for (auto& p : left) CHECK(to_real(b - a).cross(p - to_real(a)) >= -tol);
            for (auto& p : right) CHECK(to_real(b - a).cross(p - to_real(a)) <= tol);
            // convex case: the cut is exactly the hull of the kept vertices and crossings
            vector<P> h = convex_hull(poly);
            auto lh = polygon_cut(h, a, b);
            vector<PointLD> pts;
            int m = (int)h.size();
            for (int i = 0; i < m; i++) {
                P u = h[i], v = h[(i + 1) % m];
                int su = orientation(a, b, u), sv = orientation(a, b, v);
                if (su >= 0) pts.push_back(to_real(u));
                if (su * sv < 0) pts.push_back(*line_intersection(a, b, u, v));
            }
            CHECK_EQ(lh.size(), pts.size());
            long double expect = pts.size() >= 3 ? fabsl(area_ld(pts)) : 0;
            CHECK(fabsl(fabsl(area_ld(lh)) - expect) <= 1e-6L * max(1.0L, whole));
            if (!lh.empty()) CHECK(area_ld(lh) >= -1e-6L * max(1.0L, whole));
        }
    }
    // fixed: unit square, a self-touching check of boundary points, area of a triangle
    vector<P> sq{P(0, 0), P(2, 0), P(2, 2), P(0, 2)};
    CHECK_EQ(polygon_area2(sq), 8LL);
    CHECK_EQ(point_in_polygon(sq, P(1, 1)), 1);
    CHECK_EQ(point_in_polygon(sq, P(2, 1)), 0);
    CHECK_EQ(point_in_polygon(sq, P(0, 0)), 0);
    CHECK_EQ(point_in_polygon(sq, P(3, 1)), -1);
    CHECK_EQ(point_in_polygon(sq, P(-1, 0)), -1);
    CHECK_EQ(point_in_polygon(sq, P(3, 2)), -1);  // ray along the top edge
    PointLD g = polygon_centroid(sq);
    CHECK(fabsl(g.x - 1) < 1e-12 && fabsl(g.y - 1) < 1e-12);
    // a non-convex (U-shaped) polygon
    vector<P> u{P(0, 0), P(3, 0), P(3, 3), P(2, 3), P(2, 1), P(1, 1), P(1, 3), P(0, 3)};
    CHECK_EQ(point_in_polygon(u, P(1, 2)), 0);
    CHECK_EQ(point_in_polygon(u, P(2, 2)), 0);
    CHECK_EQ(point_in_polygon(u, P(0, 2)), 0);
    CHECK_EQ(polygon_area2(u), 14LL);
    test::pass();
}
