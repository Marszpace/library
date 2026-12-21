#include "test-utils.h"
#include "geometry/point-in-convex.h"
#include "geometry/convex-hull.h"

using P = Point<long long>;
using ll = long long;

int brute_in(const vector<P>& h, P p) {
    int n = (int)h.size();
    if (n == 0) return -1;
    if (n == 1) return p == h[0] ? 0 : -1;
    if (n == 2) {
        P a = h[0], b = h[1];
        bool on = (b - a).cross(p - a) == 0 && min(a.x, b.x) <= p.x && p.x <= max(a.x, b.x) &&
                  min(a.y, b.y) <= p.y && p.y <= max(a.y, b.y);
        return on ? 0 : -1;
    }
    bool boundary = false;
    for (int i = 0; i < n; i++) {
        ll o = (h[(i + 1) % n] - h[i]).cross(p - h[i]);
        if (o < 0) return -1;
        if (o == 0) boundary = true;
    }
    return boundary ? 0 : 1;
}

// the chord of the line a -> b through convex h, by checking every edge
optional<pair<PointLD, PointLD>> brute_chord(const vector<P>& h, P a, P b) {
    int n = (int)h.size();
    P d = b - a;
    vector<PointLD> pts;
    for (int i = 0; i < n; i++) {
        P u = h[i], v = h[(i + 1) % n];
        ll fu = d.cross(u - a), fv = d.cross(v - a);
        if (fu == 0) pts.push_back(to_real(u));
        if ((fu < 0 && fv > 0) || (fu > 0 && fv < 0))
            pts.push_back(to_real(u) + to_real(v - u) * ((long double)fu / (long double)(fu - fv)));
    }
    if (pts.empty()) return nullopt;
    auto key = [&](const PointLD& p) { return p.dot(to_real(d)); };
    auto lo = *min_element(pts.begin(), pts.end(), [&](auto& x, auto& y) { return key(x) < key(y); });
    auto hi = *max_element(pts.begin(), pts.end(), [&](auto& x, auto& y) { return key(x) < key(y); });
    return pair{lo, hi};
}

bool close(const PointLD& a, const PointLD& b, long double scale) {
    return fabsl(a.x - b.x) <= 1e-6L * scale && fabsl(a.y - b.y) <= 1e-6L * scale;
}

int main() {
    for (ll it = 0; it < test::iters(6000); it++) {
        ll c = it % 3 == 0 ? 2 : it % 3 == 1 ? 8 : 1000000000;
        int n = test::rand_int(0, it % 4 == 0 ? 6 : 40);
        vector<P> pts(n);
        for (auto& p : pts) p = P(test::rand_int(-c, c), test::rand_int(-c, c));
        vector<P> h = convex_hull(pts);
        int k = (int)h.size();
        if (k > 0 && it % 5 == 0) rotate(h.begin(), h.begin() + test::rand_int(0, k - 1), h.end());
        auto rp = [&] { return P(test::rand_int(-c - 1, c + 1), test::rand_int(-c - 1, c + 1)); };
        for (int q = 0; q < 20; q++) {
            P p = rp();
            if (q < 3 && k > 0) p = h[test::rand_int(0, k - 1)];
            CHECK_EQ(in_convex(h, p), brute_in(h, p));
        }
        if (k == 0) continue;
        for (int q = 0; q < 20; q++) {
            ll r = q < 10 ? 3 : c;
            P dir(test::rand_int(-r, r), test::rand_int(-r, r));
            int i = extreme_vertex(h, dir);
            CHECK(0 <= i && i < k);
            ll best = LLONG_MIN;
            for (auto& v : h) best = max(best, dir.dot(v));
            CHECK_EQ(dir.dot(h[i]), best);
        }
        for (int q = 0; q < 20; q++) {
            P a = rp(), b = rp();
            if (q < 4) a = h[test::rand_int(0, k - 1)];
            if (q < 2) b = h[test::rand_int(0, k - 1)];  // often along an edge or a diagonal
            if (q == 2) b = a + (h[(test::rand_int(0, k - 1) + 1) % k] - h[0]);
            if (a == b) continue;
            auto got = line_convex_intersection(h, a, b);
            auto want = brute_chord(h, a, b);
            CHECK_EQ(got.has_value(), want.has_value());
            if (!got) continue;
            long double scale = max(1.0L, (long double)c);
            auto [p1, p2] = *got;
            auto [w1, w2] = *want;
            CHECK((close(p1, w1, scale) && close(p2, w2, scale)) || (close(p1, w2, scale) && close(p2, w1, scale)));
        }
    }
    // a regular-ish polygon with many vertices
    vector<P> pts;
    for (int i = 0; i < 2000; i++) {
        long double t = 2 * M_PI * i / 2000;
        pts.push_back(P(llround(1e6 * cosl(t)), llround(1e6 * sinl(t))));
    }
    vector<P> h = convex_hull(pts);
    for (int q = 0; q < 2000; q++) {
        P dir(test::rand_int(-1000LL, 1000LL), test::rand_int(-1000LL, 1000LL));
        ll best = LLONG_MIN;
        for (auto& v : h) best = max(best, dir.dot(v));
        CHECK_EQ(dir.dot(h[extreme_vertex(h, dir)]), best);
        P p(test::rand_int(-1000001LL, 1000001LL), test::rand_int(-1000001LL, 1000001LL));
        CHECK_EQ(in_convex(h, p), brute_in(h, p));
    }
    test::pass();
}
