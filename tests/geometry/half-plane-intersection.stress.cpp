#include "test-utils.h"
#include "geometry/half-plane-intersection.h"
#include "geometry/convex-hull.h"

using ll = long long;
using P = Point<ll>;
using HP = pair<P, P>;

long double area(const vector<PointLD>& poly) {
    long double a = 0;
    for (size_t i = 0; i < poly.size(); i++) a += poly[i].cross(poly[(i + 1) % poly.size()]);
    return a / 2;
}

bool inside_all(const vector<HP>& hp, const PointLD& p, long double tol) {
    for (auto& [a, b] : hp) {
        PointLD d = to_real(b - a);
        if (d.cross(p - to_real(a)) / d.abs() < -tol) return false;
    }
    return true;
}

// brute: all pairwise line intersections that satisfy every half-plane, then their hull
long double brute_area(const vector<HP>& hp) {
    vector<Point<long double>> cand;
    for (size_t i = 0; i < hp.size(); i++)
        for (size_t j = 0; j < i; j++) {
            auto x = line_intersection(hp[i].first, hp[i].second, hp[j].first, hp[j].second);
            if (x && inside_all(hp, *x, 1e-9)) cand.push_back(*x);
        }
    auto h = convex_hull(cand);
    return h.size() >= 3 ? area(h) : 0;
}

int main() {
    for (ll it = 0; it < test::iters(20000); it++) {
        ll c = it % 3 == 0 ? 3 : it % 3 == 1 ? 10 : 1000;
        ll box = it % 2 ? c : 2 * c;
        vector<HP> hp = {{P(-box, -box), P(box, -box)},
                         {P(box, -box), P(box, box)},
                         {P(box, box), P(-box, box)},
                         {P(-box, box), P(-box, -box)}};
        int n = test::rand_int(0, it % 5 == 0 ? 3 : 10);
        for (int i = 0; i < n; i++) {
            P a(test::rand_int(-c, c), test::rand_int(-c, c)), b(test::rand_int(-c, c), test::rand_int(-c, c));
            if (a == b) continue;
            hp.push_back({a, b});
            if (test::rand_int(0, 5) == 0) hp.push_back({b, a});  // the opposite: a thin strip or a line
            if (test::rand_int(0, 5) == 0) hp.push_back({a + (b - a) * 2, b + (b - a) * 3});  // same line
            if (test::rand_int(0, 5) == 0) hp.push_back({a + (b - a).perp(), b + (b - a).perp()});  // parallel
        }
        shuffle(hp.begin(), hp.end(), test::rng());
        auto poly = half_plane_intersection(hp);
        long double want = brute_area(hp), got = area(poly);
        CHECK(fabsl(got - want) <= 1e-6L * max(1.0L, want));
        CHECK(poly.empty() || got > 0);
        for (auto& p : poly) CHECK(inside_all(hp, p, 1e-6));
        if (want > 1e-6) CHECK(poly.size() >= 3);
    }
    // a regular polygon from its edges, shuffled: the result has every vertex
    {
        int k = 1000;
        vector<HP> hp;
        for (int i = 0; i < k; i++) {
            long double t1 = 2 * M_PIl * i / k, t2 = 2 * M_PIl * (i + 1) / k;
            P a(llround(1e6 * cosl(t1)), llround(1e6 * sinl(t1))), b(llround(1e6 * cosl(t2)), llround(1e6 * sinl(t2)));
            hp.push_back({a, b});
        }
        shuffle(hp.begin(), hp.end(), test::rng());
        auto poly = half_plane_intersection(hp);
        CHECK(fabsl(area(poly) - brute_area(hp)) < 1e-3L * area(poly));
    }
    // empty: two opposite half-planes that do not overlap
    vector<HP> empty = {{P(0, 0), P(1, 0)}, {P(1, -1), P(0, -1)}, {P(-5, -5), P(5, -5)}, {P(5, -5), P(5, 5)},
                        {P(5, 5), P(-5, 5)}, {P(-5, 5), P(-5, -5)}};
    CHECK(half_plane_intersection(empty).empty());
    test::pass();
}
