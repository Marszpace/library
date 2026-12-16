#include "test-utils.h"
#include "ds/li-chao-tree.h"

using ll = long long;
const ll INF = numeric_limits<ll>::max();

struct Seg {
    ll a, b, l, r;  // a*x + b on l <= x < r
};

ll brute(const vector<Seg>& segs, ll x, bool mx) {
    ll res = mx ? -INF : INF;
    for (auto& s : segs) {
        if (s.l <= x && x < s.r) {
            ll v = s.a * x + s.b;
            res = mx ? max(res, v) : min(res, v);
        }
    }
    return res;
}

// Value ranges: small (many ties and crossings) or extreme (|a|, |x| <= 1e9, |b| <= 1e18).
struct Gen {
    ll xr, ar, br;
    ll x() const { return test::rand_int(-xr, xr); }
    ll a() const { return test::rand_int(-ar, ar); }
    ll b() const { return test::rand_int(-br, br); }
};

Gen rand_gen() {
    if (test::rand_int(0, 2) == 0) return {1000000000, 1000000000, 1000000000000000000LL};
    ll r = test::rand_int(1, 12);
    return {r, r, r * r};
}

template <bool Max>
void test_offline() {
    Gen g = rand_gen();
    int n = test::rand_int(0, 20);
    vector<ll> xs(n);
    for (auto& x : xs) x = g.x();
    LiChaoTree<ll, Max> lc(xs);
    vector<Seg> segs;
    for (int k = 0; k < 60; k++) {
        int type = test::rand_int(0, 2);
        if (type == 0) {
            ll a = g.a(), b = g.b();
            lc.add_line(a, b);
            segs.push_back({a, b, -INF, INF});
        } else if (type == 1) {
            ll a = g.a(), b = g.b(), l = g.x(), r = g.x();
            if (test::rand_int(0, 1)) l = min(l, r), r = max(l, r) + test::rand_int(0, 1);
            lc.add_segment(a, b, l, r);
            segs.push_back({a, b, l, r});
        } else if (n > 0) {
            ll x = xs[test::rand_int(0, n - 1)];
            CHECK_EQ(lc.query(x), brute(segs, x, Max));
        }
    }
    for (ll x : xs) CHECK_EQ(lc.query(x), brute(segs, x, Max));
}

template <bool Max>
void test_dynamic() {
    Gen g = rand_gen();
    ll lo = g.x(), hi = lo + test::rand_int<ll>(1, test::rand_int(0, 1) ? 30 : 2 * g.xr + 1);
    DynamicLiChaoTree<ll, Max> dl(lo, hi);
    vector<Seg> segs;
    auto rand_x = [&] { return test::rand_int(lo, hi - 1); };
    for (int k = 0; k < 60; k++) {
        int type = test::rand_int(0, 2);
        if (type == 0) {
            ll a = g.a(), b = g.b();
            dl.add_line(a, b);
            segs.push_back({a, b, -INF, INF});
        } else if (type == 1) {
            ll a = g.a(), b = g.b(), l = rand_x() - test::rand_int(0, 2), r = rand_x() + test::rand_int(0, 2);
            dl.add_segment(a, b, l, r);
            segs.push_back({a, b, l, r});
        } else {
            ll x = rand_x();
            CHECK_EQ(dl.query(x), brute(segs, x, Max));
        }
    }
    for (int k = 0; k < 20; k++) {
        ll x = k < 2 ? (k == 0 ? lo : hi - 1) : rand_x();
        CHECK_EQ(dl.query(x), brute(segs, x, Max));
    }
}

void test_double() {
    vector<double> xs = {-2, -0.5, 0, 1.5, 3};
    LiChaoTree<double> lc(xs);
    CHECK_EQ(lc.query(0), numeric_limits<double>::max());
    lc.add_line(1, 0);      // y = x
    lc.add_line(-1, 1);     // y = 1 - x
    lc.add_segment(0, -5, 1, 2);  // y = -5 on [1, 2)
    CHECK_EQ(lc.query(-2), -2.0);
    CHECK_EQ(lc.query(0), 0.0);
    CHECK_EQ(lc.query(1.5), -5.0);
    CHECK_EQ(lc.query(3), -2.0);
}

int main() {
    for (long long it = 0; it < test::iters(2000); it++) {
        test_offline<false>();
        test_offline<true>();
        test_dynamic<false>();
        test_dynamic<true>();
    }
    test_double();
    test::pass();
}
