#include "test-utils.h"
#include "misc/interval-cover.h"

using ll = long long;

bool covers(ll lo, ll hi, const vector<pair<ll, ll>>& iv, const vector<int>& pick) {
    for (ll x = lo; x < hi; x++) {  // unit cells [x, x + 1)
        bool ok = false;
        for (int i : pick) ok = ok || (iv[i].first <= x && x + 1 <= iv[i].second);
        if (!ok) return false;
    }
    return true;
}

int main() {
    for (ll it = 0; it < test::iters(20000); it++) {
        int n = test::rand_int(0, 10);
        ll c = it % 2 ? 6 : 15;
        vector<pair<ll, ll>> iv(n);
        for (auto& [l, r] : iv) {
            l = test::rand_int(-1LL, c), r = test::rand_int(-1LL, c);
            if (l > r) swap(l, r);
        }
        ll lo = test::rand_int(0LL, c), hi = test::rand_int(0LL, c);
        if (it % 5 == 0) swap(lo, hi);
        int best = INT_MAX;
        for (int mask = 0; mask < (1 << n); mask++) {
            vector<int> pick;
            for (int i = 0; i < n; i++)
                if (mask >> i & 1) pick.push_back(i);
            if (covers(lo, hi, iv, pick)) best = min(best, (int)pick.size());
        }
        auto got = interval_cover(lo, hi, iv);
        CHECK_EQ(got.has_value(), best != INT_MAX);
        if (got) {
            CHECK_EQ((int)got->size(), best);
            CHECK(covers(lo, hi, iv, *got));
        }
    }
    // real endpoints
    vector<pair<double, double>> iv = {{0, 1.5}, {1.4, 3}, {1, 2}, {2.9, 4.1}};
    auto got = interval_cover(0.0, 4.0, iv);
    CHECK(got && got->size() == 3);
    CHECK(!interval_cover(0.0, 4.5, iv));
    test::pass();
}
