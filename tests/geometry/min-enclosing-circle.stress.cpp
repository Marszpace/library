#include "test-utils.h"
#include "geometry/min-enclosing-circle.h"

using ll = long long;
using i128 = __int128;
using P = Point<ll>;

// exact circle: center (X / D, Y / D), squared radius R2 / D^2
struct Exact {
    i128 X, Y, D, R2;
};
i128 dist2(const Exact& e, P q) {
    i128 dx = q.x * e.D - e.X, dy = q.y * e.D - e.Y;
    return dx * dx + dy * dy;
}
Exact make(P a, P b) {
    Exact e{a.x + b.x, a.y + b.y, 2, 0};
    e.R2 = dist2(e, a);
    return e;
}
optional<Exact> make(P a, P b, P c) {
    P u = b - a, v = c - a;
    i128 den = 2 * (i128)u.cross(v);
    if (den == 0) return nullopt;
    i128 ox = (i128)v.y * u.norm2() - (i128)u.y * v.norm2(), oy = (i128)u.x * v.norm2() - (i128)v.x * u.norm2();
    Exact e{a.x * den + ox, a.y * den + oy, den, 0};
    e.R2 = dist2(e, a);
    return e;
}

// smallest candidate circle containing every point (pairs and triples)
Exact brute(const vector<P>& pts) {
    vector<Exact> cand;
    int n = (int)pts.size();
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++) {
            cand.push_back(make(pts[i], pts[j]));
            for (int k = j + 1; k < n; k++)
                if (auto e = make(pts[i], pts[j], pts[k])) cand.push_back(*e);
        }
    optional<Exact> best;
    for (auto& e : cand) {
        bool ok = true;
        for (auto& q : pts) ok = ok && dist2(e, q) <= e.R2;
        // compare R2 / D^2 exactly
        if (ok && (!best || e.R2 * best->D * best->D < best->R2 * e.D * e.D)) best = e;
    }
    return *best;
}

int main() {
    for (ll it = 0; it < test::iters(3000); it++) {
        ll c = it % 3 == 0 ? 2 : it % 3 == 1 ? 6 : 50;
        int n = test::rand_int(1, it % 4 == 0 ? 4 : 18);
        vector<P> pts(n);
        for (auto& p : pts) p = P(test::rand_int(-c, c), test::rand_int(-c, c));
        if (it % 11 == 0)  // collinear
            for (auto& p : pts) p = P(p.x, 2 * p.x + 1);
        auto mec = min_enclosing_circle(pts);
        CHECK(!mec.defining.empty() && mec.defining.size() <= 3);
        bool all_same = count(pts.begin(), pts.end(), pts[0]) == n;
        if (all_same) {
            CHECK_EQ(mec.circle.r, 0.0L);
            for (auto& q : pts) CHECK_EQ(mec.locate(q), 0);
            continue;
        }
        Exact e = brute(pts);
        long double r = sqrtl((long double)e.R2) / fabsl((long double)e.D);
        CHECK(fabsl(mec.circle.r - r) <= 1e-9L * max(1.0L, r));
        CHECK(fabsl(mec.circle.c.x - (long double)e.X / (long double)e.D) <= 1e-9L * max(1.0L, r));
        CHECK(fabsl(mec.circle.c.y - (long double)e.Y / (long double)e.D) <= 1e-9L * max(1.0L, r));
        for (int q = 0; q < n + 10; q++) {
            P p = q < n ? pts[q] : P(test::rand_int(-c - 2, c + 2), test::rand_int(-c - 2, c + 2));
            i128 d2 = dist2(e, p);
            int want = d2 < e.R2 ? 1 : d2 == e.R2 ? 0 : -1;
            CHECK_EQ(mec.locate(p), want);
        }
    }
    // large: points on a big circle of radius 5^k (Pythagorean triples), plus interior points
    vector<P> pts;
    ll R = 5LL * 5 * 5 * 5 * 5 * 5 * 5 * 5 * 5 * 5 * 5;  // 5^11 ~ 4.9e7
    for (ll x = 0; x <= R; x += R / 997) {
        ll y2 = R * R - x * x, y = (ll)sqrtl((long double)y2);
        while (y * y > y2) y--;
        while ((y + 1) * (y + 1) <= y2) y++;
        pts.push_back(P(x, y)), pts.push_back(P(-x, -y));
    }
    pts.push_back(P(R, 0)), pts.push_back(P(-R, 0)), pts.push_back(P(0, R));
    auto mec = min_enclosing_circle(pts);
    CHECK(fabsl(mec.circle.r - (long double)R) < 1e-6);
    CHECK_EQ(mec.locate(P(R, 0)), 0);
    CHECK_EQ(mec.locate(P(0, -R)), 0);
    CHECK_EQ(mec.locate(P(R - 1, 0)), 1);
    CHECK_EQ(mec.locate(P(R, 1)), -1);
    // floating points
    vector<Point<double>> fp;
    for (int i = 0; i < 1000; i++) fp.push_back(Point<double>(test::rand_real(-1, 1), test::rand_real(-1, 1)));
    auto fm = min_enclosing_circle(fp);
    for (auto& p : fp) CHECK(fm.locate(p) >= 0);
    test::pass();
}
