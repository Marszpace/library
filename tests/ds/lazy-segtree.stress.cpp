#include "test-utils.h"
#include "math/modint.h"
#include "ds/lazy-segtree.h"
#include "ds/monoids.h"

using mint = Mint<998244353>;

// Runs random operations against a naive array.
//   Spec      - the lazy spec
//   gen_val   - random leaf value (plain value; converted with to_node)
//   gen_tag   - random tag
//   to_node   - plain value -> node T
//   act       - apply a tag to a plain value (naive)
//   fold      - plain values in [l, r) -> node T, to compare with query
template <class Spec, class GV, class GT, class TN, class Act, class Fold>
void run(GV gen_val, GT gen_tag, TN to_node, Act act, Fold fold) {
    using T = typename Spec::T;
    for (long long it = 0; it < test::iters(1500); it++) {
        int n = test::rand_int(0, 20);
        vector<decltype(gen_val())> a(n);
        for (auto& x : a) x = gen_val();
        vector<T> leaves;
        for (auto& x : a) leaves.push_back(to_node(x));
        LazySegTree<Spec> st(leaves);
        for (int k = 0; k < 50; k++) {
            int type = test::rand_int(0, 4);
            int l = test::rand_int(0, n), r = test::rand_int(l, n);
            if (type == 0) {
                auto f = gen_tag();
                st.apply(l, r, f);
                for (int i = l; i < r; i++) a[i] = act(f, a[i]);
            } else if (type == 1 && n > 0) {
                int p = test::rand_int(0, n - 1);
                auto f = gen_tag();
                st.apply(p, f);
                a[p] = act(f, a[p]);
            } else if (type == 2 && n > 0) {
                int p = test::rand_int(0, n - 1);
                a[p] = gen_val();
                st.set(p, to_node(a[p]));
            } else if (type == 3 && n > 0) {
                int p = test::rand_int(0, n - 1);
                CHECK(fold(a, p, p + 1) == st.get(p));
            } else {
                CHECK(fold(a, l, r) == st.query(l, r));
            }
            if (n > 0) CHECK(fold(a, 0, n) == st.all());
        }
    }
}

template <class V>
bool operator==(const SumLen<V>& x, const SumLen<V>& y) { return x.sum == y.sum && x.len == y.len; }
template <class V>
ostream& operator<<(ostream& os, const SumLen<V>& x) { return os << "{" << x.sum << "," << x.len << "}"; }

int main() {
    using ll = long long;
    auto val = [] { return test::rand_int(-1000LL, 1000LL); };
    auto sumlen = [](ll x) { return SumLen<ll>::leaf(x); };
    auto id = [](ll x) { return x; };
    auto fold_sum = [](const vector<ll>& a, int l, int r) {
        SumLen<ll> s{0, 0};
        for (int i = l; i < r; i++) s.sum += a[i], s.len++;
        return s;
    };
    auto fold_min = [](const vector<ll>& a, int l, int r) {
        ll s = LLONG_MAX;
        for (int i = l; i < r; i++) s = min(s, a[i]);
        return s;
    };
    auto fold_max = [](const vector<ll>& a, int l, int r) {
        ll s = LLONG_MIN;
        for (int i = l; i < r; i++) s = max(s, a[i]);
        return s;
    };
    auto add = [](ll f, ll x) { return x + f; };
    auto opt = []() -> optional<ll> {
        if (test::rand_int(0, 3) == 0) return nullopt;
        return test::rand_int(-1000LL, 1000LL);
    };
    auto assign = [](optional<ll> f, ll x) { return f ? *f : x; };

    run<LazyAddSum<ll>>(val, val, sumlen, add, fold_sum);
    run<LazyAddMin<ll>>(val, val, id, add, fold_min);
    run<LazyAddMax<ll>>(val, val, id, add, fold_max);
    run<LazyAssignSum<ll>>(val, opt, sumlen, assign, fold_sum);
    run<LazyAssignMin<ll>>(val, opt, id, assign, fold_min);
    run<LazyAssignMax<ll>>(val, opt, id, assign, fold_max);
    run<LazyAffineSum<mint>>(
        [] { return mint(test::rand_int(0, 1000000)); },
        [] { return make_pair(mint(test::rand_int(0, 5)), mint(test::rand_int(0, 5))); },
        [](mint x) { return SumLen<mint>::leaf(x); },
        [](pair<mint, mint> f, mint x) { return f.first * x + f.second; },
        [](const vector<mint>& a, int l, int r) {
            SumLen<mint> s{0, 0};
            for (int i = l; i < r; i++) s.sum += a[i], s.len += 1;
            return s;
        });

    // max_right / min_left after range adds (values stay non-negative).
    for (long long it = 0; it < test::iters(2000); it++) {
        int n = test::rand_int(0, 20);
        auto a = test::rand_vec<ll>(n, 0, 5);
        vector<SumLen<ll>> leaves;
        for (ll x : a) leaves.push_back(SumLen<ll>::leaf(x));
        LazySegTree<LazyAddSum<ll>> st(leaves);
        for (int k = 0; k < 20; k++) {
            int l = test::rand_int(0, n), r = test::rand_int(l, n);
            ll v = test::rand_int(0LL, 3LL);
            st.apply(l, r, v);
            for (int i = l; i < r; i++) a[i] += v;
            ll x = test::rand_int(0LL, 40LL);
            auto pred = [&](const SumLen<ll>& s) { return s.sum <= x; };
            int p = test::rand_int(0, n), q = p;
            ll s = 0;
            while (q < n && s + a[q] <= x) s += a[q++];
            CHECK_EQ(st.max_right(p, pred), q);
            int rr = test::rand_int(0, n), ll2 = rr;
            s = 0;
            while (ll2 > 0 && s + a[ll2 - 1] <= x) s += a[--ll2];
            CHECK_EQ(st.min_left(rr, pred), ll2);
        }
    }
    test::pass();
}
