#include "test-utils.h"
#include "misc/interval-map.h"

using ll = long long;

void check_structure(const IntervalMap<int, ll>& im, const vector<ll>& a, int lo, bool maximal) {
    int hi = lo + (int)a.size();
    CHECK_EQ(im.runs.begin()->first, lo);
    CHECK_EQ(im.runs.rbegin()->first, hi);
    for (auto it = im.runs.begin(); next(it) != im.runs.end(); ++it) {
        for (int x = it->first; x < next(it)->first; x++) CHECK_EQ(it->second, a[x - lo]);
        if (maximal && it != im.runs.begin()) CHECK(prev(it)->second != it->second);
    }
}

int main() {
    for (ll it = 0; it < test::iters(3000); it++) {
        int n = test::rand_int(1, 40), lo = test::rand_int(-20, 20);
        ll init = test::rand_int(0, 2);
        IntervalMap<int, ll> im(lo, lo + n, init);
        vector<ll> a(n, init);
        bool only_assign = it % 2 == 0;
        for (int op = 0; op < 60; op++) {
            int l = test::rand_int(lo, lo + n), r = test::rand_int(lo, lo + n);
            if (l > r) swap(l, r);
            int type = test::rand_int(0, only_assign ? 1 : 3);
            if (type <= 1) {
                ll v = test::rand_int(0, 2);
                im.assign(l, r, v);
                for (int x = l; x < r; x++) a[x - lo] = v;
            } else if (type == 2) {
                ll add = test::rand_int(-1, 1);
                im.update(l, r, [&](int s, int e, ll& v) {
                    CHECK(l <= s && s < e && e <= r);
                    v += add;
                });
                for (int x = l; x < r; x++) a[x - lo] += add;
            } else {
                int expect = l, pieces = 0;
                im.for_each(l, r, [&](int s, int e, const ll& v) {
                    CHECK_EQ(s, expect);
                    CHECK(s < e && e <= r);
                    for (int x = s; x < e; x++) CHECK_EQ(v, a[x - lo]);
                    expect = e;
                    pieces++;
                });
                CHECK_EQ(expect, l < r ? r : l);
                if (l == r) CHECK_EQ(pieces, 0);
            }
            int x = test::rand_int(lo, lo + n - 1);
            CHECK_EQ(im.get(x), a[x - lo]);
            check_structure(im, a, lo, only_assign);
        }
    }
    // set of disjoint intervals with V = bool
    IntervalMap<ll, bool> s(0, 1000000000000LL, false);
    s.assign(5, 10, true), s.assign(10, 20, true), s.assign(30, 40, true), s.assign(15, 35, false);
    vector<pair<ll, ll>> got;
    s.for_each(0, 1000000000000LL, [&](ll l, ll r, bool v) {
        if (v) got.push_back({l, r});
    });
    CHECK_EQ(got, (vector<pair<ll, ll>>{{5, 15}, {35, 40}}));
    CHECK_EQ(s.runs.size(), (size_t)6);  // 0, 5, 15, 35, 40 and the sentinel
    test::pass();
}
