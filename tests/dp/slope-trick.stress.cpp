#include <bits/stdc++.h>
using namespace std;
#include "dp/slope-trick.h"
#include "test-utils.h"

using ll = long long;

// f on the integer grid [-R, R]; checks stay well inside, far from edge effects.
const int R = 2000;

struct Brute {
    vector<ll> f = vector<ll>(2 * R + 1, 0);
    ll& at(int x) { return f[x + R]; }
    template <class G>
    void add(G g) {
        for (int x = -R; x <= R; x++) at(x) += g(x);
    }
    void window(int a, int b) {  // g(x) = min_{x - b <= y <= x - a} f(y)
        vector<ll> g(f.size());
        for (int x = -R; x <= R; x++) {
            ll best = LLONG_MAX;
            for (int y = max(-R, x - b); y <= min(R, x - a); y++) best = min(best, at(y));
            g[x + R] = best == LLONG_MAX ? at(x < 0 ? -R : R) : best;
        }
        f = g;
    }
    void prefix_min() {
        for (size_t i = 1; i < f.size(); i++) f[i] = min(f[i], f[i - 1]);
    }
    void suffix_min() {
        for (size_t i = f.size() - 1; i-- > 0;) f[i] = min(f[i], f[i + 1]);
    }
};

int main() {
    for (int it = 0; it < test::iters(400); it++) {
        SlopeTrick<ll> st, other;
        Brute br, br_other;
        int ops = (int)test::rand_int(0, 30);
        for (int op = 0; op < ops; op++) {
            int type = (int)test::rand_int(0, 8);
            ll a = test::rand_int(-50, 50);
            if (type == 0) {
                st.add_const(a), br.add([&](int) { return a; });
            } else if (type == 1) {
                st.add_x_minus_a(a), br.add([&](int x) { return max(0LL, x - a); });
            } else if (type == 2) {
                st.add_a_minus_x(a), br.add([&](int x) { return max(0LL, a - x); });
            } else if (type == 3) {
                st.add_abs(a), br.add([&](int x) { return llabs(x - a); });
            } else if (type == 4) {
                st.prefix_min(), br.prefix_min();
            } else if (type == 5) {
                st.suffix_min(), br.suffix_min();
            } else if (type == 6) {
                int lo = (int)test::rand_int(-3, 3), hi = lo + (int)test::rand_int(0, 3);
                st.sliding_window_min(lo, hi), br.window(lo, hi);
            } else if (type == 7) {
                int s = (int)test::rand_int(-3, 3);
                st.shift(s), br.window(s, s);
            } else {  // build another function and merge it in
                ll b = test::rand_int(-50, 50);
                other.add_abs(b), br_other.add([&](int x) { return llabs(x - b); });
                if (test::rand_int(0, 2) == 0) {
                    st.merge(other);
                    for (int x = -R; x <= R; x++) br.at(x) += br_other.at(x);
                    br_other = Brute();
                    CHECK(other.left.empty() && other.right.empty() && other.get_min() == 0);
                }
            }
            ll mn = *min_element(br.f.begin() + R / 2, br.f.end() - R / 2);
            CHECK_EQ(st.get_min(), mn);
            for (int x = -150; x <= 150; x += 7) CHECK_EQ(st.eval(x), br.at(x));
            // minimizers are [top_left, top_right]
            if (!st.left.empty()) CHECK_EQ(br.at((int)st.top_left()), mn);
            if (!st.right.empty()) CHECK_EQ(br.at((int)st.top_right()), mn);
            if (!st.left.empty()) CHECK(br.at((int)st.top_left() - 1) > mn);
            if (!st.right.empty()) CHECK(br.at((int)st.top_right() + 1) > mn);
        }
    }
    // making a sequence non-decreasing with cost sum |a_i - b_i|
    for (int it = 0; it < test::iters(300); it++) {
        int n = (int)test::rand_int(1, 8);
        vector<ll> a(n);
        for (auto& x : a) x = test::rand_int(0, 6);
        SlopeTrick<ll> f;
        for (ll x : a) f.prefix_min(), f.add_abs(x);
        // brute: values of b in [0, 6] suffice
        vector<ll> dp(7, 0);
        for (ll x : a) {
            vector<ll> nd(7);
            ll run = LLONG_MAX;
            for (int v = 0; v <= 6; v++) run = min(run, dp[v]), nd[v] = run + llabs(v - x);
            dp = nd;
        }
        CHECK_EQ(f.get_min(), *min_element(dp.begin(), dp.end()));
    }
    test::pass();
}
