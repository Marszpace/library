#include "test-utils.h"
#include "ds/line-container.h"

using ll = long long;

ll brute(const vector<pair<ll, ll>>& lines, ll x, bool mx) {
    ll res = lines[0].first * x + lines[0].second;
    for (auto [a, b] : lines) res = mx ? max(res, a * x + b) : min(res, a * x + b);
    return res;
}

template <bool Max>
void run(ll xr, ll ar, ll br) {
    LineContainer<ll, Max> hull;
    vector<pair<ll, ll>> lines;
    int ops = test::rand_int(1, 80);
    for (int k = 0; k < ops; k++) {
        if (lines.empty() || test::rand_int(0, 1)) {
            ll a = test::rand_int(-ar, ar), b = test::rand_int(-br, br);
            hull.add(a, b);
            lines.push_back({a, b});
            CHECK(hull.size() <= (int)lines.size());
        } else {
            ll x = test::rand_int(-xr, xr);
            CHECK_EQ(hull.query(x), brute(lines, x, Max));
        }
    }
    if (!lines.empty())
        for (int k = 0; k < 20; k++) {
            ll x = test::rand_int(-xr, xr);
            CHECK_EQ(hull.query(x), brute(lines, x, Max));
        }
}

void test_double() {
    LineContainer<double, true> hull;  // max
    hull.add(1, 0);
    hull.add(-1, 0);
    hull.add(0, 0.5);
    CHECK_EQ(hull.query(0), 0.5);
    CHECK_EQ(hull.query(0.25), 0.5);
    CHECK_EQ(hull.query(2), 2.0);
    CHECK_EQ(hull.query(-3), 3.0);
}

int main() {
    for (long long it = 0; it < test::iters(3000); it++) {
        ll r = test::rand_int(1, 10);
        run<false>(r, r, r * r);
        run<true>(r, r, r * r);
        run<false>(1000000000, 1000000000, 1000000000000000000LL);
        run<true>(1000000000, 1000000000, 1000000000000000000LL);
    }
    test_double();
    test::pass();
}
