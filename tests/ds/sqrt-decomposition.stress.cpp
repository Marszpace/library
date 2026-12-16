#include "test-utils.h"
#include "math/modint.h"
#include "ds/monoids.h"
#include "ds/sqrt-decomposition.h"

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
    int n = test::rand_int(0, 40);
    vector<F> a(n);
    for (auto& f : a) f = rand_f();
    SqrtSequence<LazyNone<M>> tr(a);
    for (int k = 0; k < 150; k++) {
        int n_ = (int)a.size(), type = test::rand_int(0, 7);
        int l = test::rand_int(0, n_), r = test::rand_int(0, n_);
        if (l > r) swap(l, r);
        if (type == 0) {
            F x = rand_f();
            tr.insert(l, x);
            a.insert(a.begin() + l, x);
        } else if (type == 1 && n_ > 0) {
            int p = test::rand_int(0, n_ - 1);
            tr.erase(p);
            a.erase(a.begin() + p);
        } else if (type == 2) {
            tr.reverse(l, r);
            std::reverse(a.begin() + l, a.begin() + r);
        } else if (type == 3 && n_ > 0) {
            int p = test::rand_int(0, n_ - 1);
            F x = rand_f();
            tr.set(p, x);
            a[p] = x;
            CHECK_EQ(tr.get(p), x);
        } else {
            CHECK_EQ(tr.query(l, r), fold(a, l, r));
        }
        CHECK_EQ(tr.size(), (int)a.size());
        CHECK_EQ(tr.query(0, tr.size()), fold(a, 0, (int)a.size()));
    }
    CHECK_EQ(tr.to_vector(), a);
}

// Lazy affine tags plus reverse; values are sums.
void test_lazy() {
    using L = LazyAffineSum<mint>;
    using S = SumLen<mint>;
    int n = test::rand_int(0, 40);
    vector<mint> a(n);
    vector<S> leaves(n);
    for (int i = 0; i < n; i++) a[i] = test::rand_int(0, 9), leaves[i] = S::leaf(a[i]);
    SqrtSequence<L> tr(leaves);
    for (int k = 0; k < 150; k++) {
        int n_ = (int)a.size(), type = test::rand_int(0, 5);
        int l = test::rand_int(0, n_), r = test::rand_int(0, n_);
        if (l > r) swap(l, r);
        if (type == 0) {
            mint x = test::rand_int(0, 9);
            tr.insert(l, S::leaf(x));
            a.insert(a.begin() + l, x);
        } else if (type == 1 && n_ > 0) {
            int p = test::rand_int(0, n_ - 1);
            tr.erase(p);
            a.erase(a.begin() + p);
        } else if (type == 2) {
            tr.reverse(l, r);
            std::reverse(a.begin() + l, a.begin() + r);
        } else if (type == 3) {
            F f = rand_f();
            tr.apply(l, r, f);
            for (int i = l; i < r; i++) a[i] = f.first * a[i] + f.second;
        } else {
            mint s = 0;
            for (int i = l; i < r; i++) s += a[i];
            auto got = tr.query(l, r);
            CHECK_EQ(got.sum, s);
            CHECK_EQ(got.len, mint(r - l));
        }
    }
    auto v = tr.to_vector();
    CHECK_EQ(v.size(), a.size());
    for (int i = 0; i < (int)a.size(); i++) CHECK_EQ(v[i].sum, a[i]);
}

int main() {
    for (long long it = 0; it < test::iters(1000); it++) {
        test_composite();
        test_lazy();
    }
    test::pass();
}
