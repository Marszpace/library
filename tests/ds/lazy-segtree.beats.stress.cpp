#include "test-utils.h"
#include "ds/lazy-segtree.h"
#include "ds/monoids.h"

using ll = long long;
using B = LazyChminChmaxAddSum<ll>;
using M = LazyModSum<ll>;

// Naive summary of a[l, r) in the same shape as B::T (fields that matter).
array<ll, 6> naive_beats(const vector<ll>& a, int l, int r) {
    ll sum = 0, mx = -B::INF, mn = B::INF, maxc = 0, minc = 0;
    for (int i = l; i < r; i++) sum += a[i], mx = max(mx, a[i]), mn = min(mn, a[i]);
    for (int i = l; i < r; i++) maxc += a[i] == mx, minc += a[i] == mn;
    return {sum, r - l, mx, maxc, mn, minc};
}
array<ll, 6> fields(const B::T& x) { return {x.sum, x.len, x.max1, x.maxc, x.min1, x.minc}; }

void test_beats(int max_n, ll range, int iters) {
    for (long long it = 0; it < test::iters(iters); it++) {
        int n = test::rand_int(0, max_n);
        auto a = test::rand_vec<ll>(n, -range, range);
        vector<B::T> leaves;
        for (ll x : a) leaves.push_back(B::leaf(x));
        LazySegTree<B> st(leaves);
        for (int k = 0; k < 60; k++) {
            int type = test::rand_int(0, 6);
            int l = test::rand_int(0, n), r = test::rand_int(l, n);
            ll x = test::rand_int(-range, range);
            if (type == 0) {
                st.apply(l, r, B::chmin(x));
                for (int i = l; i < r; i++) a[i] = min(a[i], x);
            } else if (type == 1) {
                st.apply(l, r, B::chmax(x));
                for (int i = l; i < r; i++) a[i] = max(a[i], x);
            } else if (type == 2) {
                ll d = test::rand_int(-range / 4, range / 4);
                st.apply(l, r, B::add(d));
                for (int i = l; i < r; i++) a[i] += d;
            } else if (type == 3) {
                st.apply(l, r, B::assign(x));
                for (int i = l; i < r; i++) a[i] = x;
            } else if (type == 4 && n > 0) {
                int p = test::rand_int(0, n - 1);
                a[p] = x;
                st.set(p, B::leaf(x));
            } else if (type == 5 && n > 0) {
                int p = test::rand_int(0, n - 1);
                CHECK(naive_beats(a, p, p + 1) == fields(st.get(p)));
            } else {
                CHECK(naive_beats(a, l, r) == fields(st.query(l, r)));
            }
            CHECK(naive_beats(a, 0, n) == fields(st.all()));
        }
    }
}

void test_mod(int max_n, ll range, int iters) {
    for (long long it = 0; it < test::iters(iters); it++) {
        int n = test::rand_int(0, max_n);
        auto a = test::rand_vec<ll>(n, 0, range);
        vector<M::T> leaves;
        for (ll x : a) leaves.push_back(M::leaf(x));
        LazySegTree<M> st(leaves);
        for (int k = 0; k < 60; k++) {
            int type = test::rand_int(0, 3);
            int l = test::rand_int(0, n), r = test::rand_int(l, n);
            if (type == 0) {
                ll m = test::rand_int(1LL, range + 1);
                st.apply(l, r, m);
                for (int i = l; i < r; i++) a[i] %= m;
            } else if (type == 1 && n > 0) {
                int p = test::rand_int(0, n - 1);
                a[p] = test::rand_int(0LL, range);
                st.set(p, M::leaf(a[p]));
            } else {
                ll sum = 0, mx = 0;
                for (int i = l; i < r; i++) sum += a[i], mx = max(mx, a[i]);
                auto got = st.query(l, r);
                CHECK_EQ(got.sum, sum);
                CHECK_EQ(got.max, mx);
            }
        }
    }
}

int main() {
    // Small value ranges force many equal values (the 1- and 2-distinct-value cases).
    test_beats(1, 3, 300);
    test_beats(12, 3, 1500);
    test_beats(30, 10, 1500);
    test_beats(30, 1000000000000LL, 1000);
    test_mod(1, 10, 300);
    test_mod(30, 20, 1500);
    test_mod(30, 1000000000, 1000);

    // Extremes: values near the documented bound with chmin/chmax/add mixed.
    {
        ll big = (ll)4e18;
        vector<B::T> leaves = {B::leaf(big), B::leaf(-big), B::leaf(0)};
        LazySegTree<B> st(leaves);
        st.apply(0, 3, B::chmin(big - 1));
        st.apply(0, 3, B::chmax(-big + 1));
        st.apply(0, 3, B::add(-1));
        CHECK(fields(st.query(0, 3)) == (array<ll, 6>{-3, 3, big - 2, 1, -big, 1}));
    }
    test::pass();
}
