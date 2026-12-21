#include "test-utils.h"
#include "geometry/lines-segments.h"

using P = Point<long long>;
using ll = long long;

bool close(long double a, long double b) { return fabsl(a - b) <= 1e-6L * max(1.0L, fabsl(b)); }
bool close(const PointLD& a, const PointLD& b) { return close(a.x, b.x) && close(a.y, b.y); }

// brute: p on [a, b] via collinearity and bounding box
bool brute_on(P p, P a, P b) {
    return (b - a).cross(p - a) == 0 && min(a.x, b.x) <= p.x && p.x <= max(a.x, b.x) && min(a.y, b.y) <= p.y &&
           p.y <= max(a.y, b.y);
}

// brute segment intersection with exact rationals: empty, a point, or an overlap [lo, hi]
struct Inter {
    int kind;  // 0 none, 1 single point, 2 overlap
    PointLD p, q;
};
Inter brute_inter(P a, P b, P c, P d) {
    if (a == b && c == d) return a == c ? Inter{1, to_real(a), {}} : Inter{0, {}, {}};
    if (a == b) return brute_on(a, c, d) ? Inter{1, to_real(a), {}} : Inter{0, {}, {}};
    if (c == d) return brute_on(c, a, b) ? Inter{1, to_real(c), {}} : Inter{0, {}, {}};
    ll den = (b - a).cross(d - c);
    if (den != 0) {
        ll tn = (c - a).cross(d - c), un = (c - a).cross(b - a);
        if (den < 0) den = -den, tn = -tn, un = -un;
        if (tn < 0 || tn > den || un < 0 || un > den) return {0, {}, {}};
        long double t = (long double)tn / den;
        return {1, to_real(a) + to_real(b - a) * t, {}};
    }
    if ((b - a).cross(c - a) != 0) return {0, {}, {}};
    // collinear: positions along v
    P v = b - a;
    ll s0 = 0, s1 = v.dot(b - a), s2 = v.dot(c - a), s3 = v.dot(d - a);
    ll lo = max(min(s0, s1), min(s2, s3)), hi = min(max(s0, s1), max(s2, s3));
    if (lo > hi) return {0, {}, {}};
    auto at = [&](ll s) { return to_real(a) + to_real(v) * ((long double)s / v.norm2()); };
    if (lo == hi) return {1, at(lo), {}};
    return {2, at(lo), at(hi)};
}

long double brute_dist_ps(PointLD p, PointLD a, PointLD b) {
    PointLD v = b - a;
    long double t = v.norm2() == 0 ? 0 : clamp((p - a).dot(v) / v.norm2(), 0.0L, 1.0L);
    return (p - (a + v * t)).abs();
}

void check_case(P a, P b, P c, P d, P p) {
    CHECK_EQ(on_segment(p, a, b), brute_on(p, a, b));
    Inter in = brute_inter(a, b, c, d);
    CHECK_EQ(segments_intersect(a, b, c, d), in.kind != 0);
    auto got = segment_intersection(a, b, c, d);
    CHECK_EQ((int)got.size(), in.kind);
    if (in.kind == 1) CHECK(close(got[0], in.p));
    if (in.kind == 2) CHECK((close(got[0], in.p) && close(got[1], in.q)) || (close(got[0], in.q) && close(got[1], in.p)));

    if (a != b) {
        CHECK(close(dist_point_line(p, a, b), fabsl((long double)(b - a).cross(p - a)) / (b - a).abs()));
        PointLD h = projection(p, a, b);
        CHECK(fabsl((h - to_real(p)).dot(to_real(b - a))) <= 1e-6L * (b - a).norm2() * max(1.0L, (p - a).abs()));
        CHECK(fabsl((h - to_real(a)).cross(to_real(b - a))) <= 1e-6L * (b - a).norm2() * max(1.0L, (p - a).abs()));
        PointLD r = reflection(p, a, b);
        CHECK(close((r + to_real(p)) / 2, h));
    }
    CHECK(close(dist_point_segment(p, a, b), brute_dist_ps(to_real(p), to_real(a), to_real(b))));
    if (c != d && a != b) {
        auto x = line_intersection(a, b, c, d);
        CHECK_EQ(x.has_value(), (b - a).cross(d - c) != 0);
        if (x) {
            long double scale = max(1.0L, x->abs()) * (b - a).abs() * (d - c).abs();
            CHECK(fabsl((*x - to_real(a)).cross(to_real(b - a))) <= 1e-6L * scale);
            CHECK(fabsl((*x - to_real(c)).cross(to_real(d - c))) <= 1e-6L * scale);
        }
    }
    // dist_segments: ternary search on a convex function of the parameter along [a, b]
    long double want;
    if (in.kind != 0) {
        want = 0;
    } else {
        long double lo = 0, hi = 1;
        PointLD ra = to_real(a), v = to_real(b - a);
        auto f = [&](long double t) { return brute_dist_ps(ra + v * t, to_real(c), to_real(d)); };
        for (int k = 0; k < 200; k++) {
            long double m1 = lo + (hi - lo) / 3, m2 = hi - (hi - lo) / 3;
            if (f(m1) < f(m2)) hi = m2;
            else lo = m1;
        }
        want = min({f(lo), f(0), f(1)});
    }
    CHECK(fabsl(dist_segments(a, b, c, d) - want) <= 1e-6L * max(1.0L, want));
}

int main() {
    for (ll it = 0; it < test::iters(100000); it++) {
        ll c = it % 3 == 0 ? 2 : it % 3 == 1 ? 6 : 1000000;
        auto rp = [&] { return P(test::rand_int(-c, c), test::rand_int(-c, c)); };
        P a = rp(), b = rp(), cc = rp(), d = rp(), p = rp();
        if (it % 5 == 0) {  // collinear configurations
            P v(test::rand_int(-2LL, 2LL), test::rand_int(-2LL, 2LL));
            P o = rp();
            auto on = [&] { return o + v * test::rand_int(-4LL, 4LL); };
            a = on(), b = on(), cc = on(), d = on();
            if (it % 10 == 0) p = on();
        }
        check_case(a, b, cc, d, p);
    }
    // similarity map: sends p0 -> q0 and p1 -> q1, scales by |dq| / |dp|, keeps orientation
    for (ll it = 0; it < test::iters(20000); it++) {
        auto rp = [] { return P(test::rand_int(-100LL, 100LL), test::rand_int(-100LL, 100LL)); };
        P p0 = rp(), p1 = rp(), q0 = rp(), q1 = rp(), r = rp(), s = rp();
        if (p0 == p1) continue;
        CHECK(close(similarity_map(p0, p1, q0, q1, p0), to_real(q0)));
        CHECK(close(similarity_map(p0, p1, q0, q1, p1), to_real(q1)));
        long double k = (q1 - q0).abs() / (p1 - p0).abs();
        PointLD mr = similarity_map(p0, p1, q0, q1, r), ms = similarity_map(p0, p1, q0, q1, s);
        CHECK(fabsl((mr - ms).abs() - k * (r - s).abs()) <= 1e-6L * max(1.0L, k * (r - s).abs()));
        if (q0 != q1) {
            long double want = (long double)(p1 - p0).cross(r - p0) * k * k;
            long double got = (to_real(q1 - q0)).cross(mr - to_real(q0));
            CHECK(fabsl(got - want) <= 1e-6L * max(1.0L, fabsl(want)));
        }
    }
    // fixed cases
    CHECK(segments_intersect(P(0, 0), P(2, 2), P(0, 2), P(2, 0)));
    CHECK(!segments_intersect(P(0, 0), P(1, 1), P(2, 2), P(3, 3)));
    CHECK(segments_intersect(P(0, 0), P(2, 2), P(2, 2), P(3, 3)));  // touching ends
    CHECK_EQ(segment_intersection(P(0, 0), P(4, 0), P(1, 0), P(6, 0)).size(), (size_t)2);
    CHECK_EQ(segment_intersection(P(0, 0), P(4, 0), P(4, 0), P(6, 0)).size(), (size_t)1);
    CHECK(!line_intersection(P(0, 0), P(1, 1), P(1, 0), P(2, 1)));
    test::pass();
}
