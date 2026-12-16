#include "test-utils.h"
#include "math/modint.h"
#include "ds/segtree.h"
#include "ds/monoids.h"

using mint = Mint<998244353>;

// String concatenation: a non-commutative monoid with easy-to-read failures.
struct MonoidConcat {
    using T = string;
    static T e() { return ""; }
    static T op(const T& a, const T& b) { return a + b; }
};

template <class M, class Gen>
void run_basic(Gen gen) {
    using T = typename M::T;
    for (long long it = 0; it < test::iters(1500); it++) {
        int n = test::rand_int(0, 20);
        vector<T> a(n);
        for (auto& x : a) x = gen();
        SegTree<M> st = it % 2 ? SegTree<M>(a) : SegTree<M>(n);
        if (it % 2 == 0)
            for (int i = 0; i < n; i++) st.set(i, a[i]);
        auto naive = [&](int l, int r) {
            T s = M::e();
            for (int i = l; i < r; i++) s = M::op(s, a[i]);
            return s;
        };
        for (int k = 0; k < 40; k++) {
            if (n > 0 && test::rand_int(0, 2) == 0) {
                int p = test::rand_int(0, n - 1);
                a[p] = gen();
                st.set(p, a[p]);
                CHECK(st.get(p) == a[p]);
            } else {
                int l = test::rand_int(0, n), r = test::rand_int(l, n);
                CHECK(st.query(l, r) == naive(l, r));
            }
            CHECK(st.all() == naive(0, n));
        }
    }
}

int main() {
    run_basic<MonoidSum<long long>>([] { return test::rand_int(-1000000000LL, 1000000000LL); });
    run_basic<MonoidMin<int>>([] { return test::rand_int(-5, 5); });
    run_basic<MonoidMax<int>>([] { return test::rand_int(-5, 5); });
    run_basic<MonoidConcat>([] { return string(1, char('a' + test::rand_int(0, 3))); });
    run_basic<MonoidAffine<mint>>([] { return make_pair(mint(test::rand_int(0, 9)), mint(test::rand_int(0, 9))); });
    run_basic<MonoidMinCount<int>>([] { return make_pair(test::rand_int(0, 3), 1LL); });

    // Index monoids: leaves carry their own index.
    for (long long it = 0; it < test::iters(1000); it++) {
        int n = test::rand_int(1, 20);
        auto v = test::rand_vec(n, 0, 4);
        vector<pair<int, int>> leaves(n);
        for (int i = 0; i < n; i++) leaves[i] = {v[i], i};
        SegTree<MonoidMinIndex<int>> mn(leaves);
        SegTree<MonoidMaxIndex<int>> mx(leaves);
        int l = test::rand_int(0, n - 1), r = test::rand_int(l + 1, n);
        int bi = l, wi = l;
        for (int i = l; i < r; i++) {
            if (v[i] < v[bi]) bi = i;
            if (v[i] > v[wi]) wi = i;
        }
        CHECK_EQ(mn.query(l, r), make_pair(v[bi], bi));
        CHECK_EQ(mx.query(l, r), make_pair(v[wi], wi));
    }

    // max_right / min_left with "sum <= X" on non-negative values.
    for (long long it = 0; it < test::iters(3000); it++) {
        int n = test::rand_int(0, 20);
        auto a = test::rand_vec<long long>(n, 0, 5);
        SegTree<MonoidSum<long long>> st(a);
        for (int k = 0; k < 20; k++) {
            long long x = test::rand_int(0LL, 30LL);
            auto pred = [&](long long s) { return s <= x; };
            int l = test::rand_int(0, n);
            int r = l;
            long long s = 0;
            while (r < n && s + a[r] <= x) s += a[r++];
            CHECK_EQ(st.max_right(l, pred), r);
            int rr = test::rand_int(0, n), ll = rr;
            s = 0;
            while (ll > 0 && s + a[ll - 1] <= x) s += a[--ll];
            CHECK_EQ(st.min_left(rr, pred), ll);
        }
    }
    test::pass();
}
