#include "test-utils.h"
#include "math/modint.h"
#include "ds/monoids.h"
#include "ds/implicit-treap.h"

using mint = Mint<998244353>;
using F = pair<mint, mint>;
using M = MonoidAffine<mint>;

F rand_f() { return {test::rand_int(0, 9), test::rand_int(0, 9)}; }

F fold(const vector<F>& a, int l, int r) {
    F res = M::e();
    for (int i = l; i < r; i++) res = M::op(res, a[i]);
    return res;
}

// Non-commutative monoid, no tags: reverse must keep folds in the right order.
void test_composite() {
    ImplicitTreap<LazyNone<M>> tr;
    int n = test::rand_int(0, 12);
    vector<F> a(n);
    for (auto& f : a) f = rand_f();
    int root = tr.build(a);
    for (int k = 0; k < 80; k++) {
        int n_ = (int)a.size(), type = test::rand_int(0, 7);
        int l = test::rand_int(0, n_), r = test::rand_int(0, n_);
        if (l > r) swap(l, r);
        if (type == 0) {
            F x = rand_f();
            tr.insert(root, l, x);
            a.insert(a.begin() + l, x);
        } else if (type == 1 && n_ > 0) {
            int p = test::rand_int(0, n_ - 1);
            tr.erase(root, p);
            a.erase(a.begin() + p);
        } else if (type == 2) {
            tr.reverse(root, l, r);
            std::reverse(a.begin() + l, a.begin() + r);
        } else if (type == 3 && n_ > 0) {
            int p = test::rand_int(0, n_ - 1);
            F x = rand_f();
            tr.set(root, p, x);
            a[p] = x;
            CHECK_EQ(tr.get(root, p), x);
        } else if (type == 4) {  // rotate: split and merge in the other order
            auto [x, y] = tr.split(root, l);
            root = tr.merge(y, x);
            rotate(a.begin(), a.begin() + l, a.end());
        } else {
            CHECK_EQ(tr.query(root, l, r), fold(a, l, r));
        }
        CHECK_EQ(tr.size(root), (int)a.size());
        CHECK_EQ(tr.all(root), fold(a, 0, (int)a.size()));
    }
    CHECK_EQ(tr.to_vector(root), a);
}

// Lazy affine tags plus reverse; values are sums.
void test_lazy() {
    using L = LazyAffineSum<mint>;
    using S = SumLen<mint>;
    ImplicitTreap<L> tr;
    int n = test::rand_int(0, 12);
    vector<mint> a(n);
    vector<S> leaves(n);
    for (int i = 0; i < n; i++) a[i] = test::rand_int(0, 9), leaves[i] = S::leaf(a[i]);
    int root = tr.build(leaves);
    for (int k = 0; k < 80; k++) {
        int n_ = (int)a.size(), type = test::rand_int(0, 5);
        int l = test::rand_int(0, n_), r = test::rand_int(0, n_);
        if (l > r) swap(l, r);
        if (type == 0) {
            mint x = test::rand_int(0, 9);
            tr.insert(root, l, S::leaf(x));
            a.insert(a.begin() + l, x);
        } else if (type == 1 && n_ > 0) {
            int p = test::rand_int(0, n_ - 1);
            tr.erase(root, p);
            a.erase(a.begin() + p);
        } else if (type == 2) {
            tr.reverse(root, l, r);
            std::reverse(a.begin() + l, a.begin() + r);
        } else if (type == 3) {
            F f = rand_f();
            tr.apply(root, l, r, f);
            for (int i = l; i < r; i++) a[i] = f.first * a[i] + f.second;
        } else {
            mint s = 0;
            for (int i = l; i < r; i++) s += a[i];
            auto got = tr.query(root, l, r);
            CHECK_EQ(got.sum, s);
            CHECK_EQ(got.len, mint(r - l));
        }
    }
    auto v = tr.to_vector(root);
    CHECK_EQ(v.size(), a.size());
    for (int i = 0; i < (int)a.size(); i++) CHECK_EQ(v[i].sum, a[i]);
}

// Sorted sequence: split_by finds the lower bound.
void test_split_by() {
    ImplicitTreap<LazyNone<MonoidMax<int>>> tr;
    vector<int> a;
    int root = 0;
    for (int k = 0; k < 60; k++) {
        int x = test::rand_int(-10, 10);
        auto [lo, hi] = tr.split_by(root, [&](int v) { return v < x; });
        int lb = int(lower_bound(a.begin(), a.end(), x) - a.begin());
        CHECK_EQ(tr.size(lo), lb);
        CHECK_EQ(tr.all(lo), lb ? a[lb - 1] : numeric_limits<int>::lowest());
        if (test::rand_int(0, 1)) {
            root = tr.merge(tr.merge(lo, tr.make(x)), hi);
            a.insert(a.begin() + lb, x);
        } else {
            root = tr.merge(lo, hi);
        }
    }
    CHECK_EQ(tr.to_vector(root), a);
}

int main() {
    for (long long it = 0; it < test::iters(1000); it++) {
        test_composite();
        test_lazy();
        test_split_by();
    }
    test::pass();
}
