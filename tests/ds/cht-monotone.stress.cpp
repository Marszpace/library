#include "test-utils.h"
#include "ds/cht-monotone.h"

using ll = long long;

ll brute(const vector<pair<ll, ll>>& lines, ll x, bool mx) {
    ll res = lines[0].first * x + lines[0].second;
    for (auto [a, b] : lines) res = mx ? max(res, a * x + b) : min(res, a * x + b);
    return res;
}

// mode 0: arbitrary queries; 1: non-decreasing x; 2: non-increasing x.
template <bool Max>
void run(ll xr, ll ar, ll br, int mode) {
    MonotoneCHT<ll, Max> cht;
    vector<pair<ll, ll>> lines;
    ll lo_a = 0, hi_a = 0;  // slope range so far; new slopes go outside it
    ll last_x = mode == 2 ? xr : -xr;
    int ops = test::rand_int(1, 80);
    for (int k = 0; k < ops; k++) {
        if (lines.empty() || test::rand_int(0, 1)) {
            ll a;
            if (lines.empty()) a = test::rand_int(-ar, ar), lo_a = hi_a = a;
            else if (test::rand_int(0, 1) && lo_a > -ar) a = lo_a = test::rand_int(-ar, lo_a);
            else if (hi_a < ar) a = hi_a = test::rand_int(hi_a, ar);
            else a = lo_a = test::rand_int(-ar, lo_a);
            ll b = test::rand_int(-br, br);
            cht.add(a, b);
            lines.push_back({a, b});
        } else {
            ll x;
            if (mode == 0) x = test::rand_int(-xr, xr), CHECK_EQ(cht.query(x), brute(lines, x, Max));
            else if (mode == 1) x = last_x = test::rand_int(last_x, xr), CHECK_EQ(cht.query_increasing(x), brute(lines, x, Max));
            else x = last_x = test::rand_int(-xr, last_x), CHECK_EQ(cht.query_decreasing(x), brute(lines, x, Max));
        }
    }
    if (mode == 0 && !lines.empty())
        for (int k = 0; k < 20; k++) {
            ll x = test::rand_int(-xr, xr);
            CHECK_EQ(cht.query(x), brute(lines, x, Max));
        }
}

int main() {
    for (long long it = 0; it < test::iters(2000); it++) {
        for (int mode = 0; mode < 3; mode++) {
            ll r = test::rand_int(1, 10);
            run<false>(r, r, r * r, mode);
            run<true>(r, r, r * r, mode);
            run<false>(1000000000, 1000000000, 1000000000000000000LL, mode);
            run<true>(1000000000, 1000000000, 1000000000000000000LL, mode);
        }
    }
    MonotoneCHT<double> d;
    d.add(1, 0), d.add(-1, 0);
    CHECK_EQ(d.query(2.5), -2.5);
    CHECK_EQ(d.query(-1), -1.0);
    test::pass();
}
