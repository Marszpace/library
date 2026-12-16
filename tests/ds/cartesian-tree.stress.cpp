#include "test-utils.h"
#include "ds/cartesian-tree.h"

// Brute force: the root of [l, r) is its leftmost best element.
template <class Cmp>
int build(const vector<int>& a, int l, int r, int par, CartesianTree& ct, Cmp cmp) {
    if (l >= r) return -1;
    int m = l;
    for (int i = l + 1; i < r; i++)
        if (cmp(a[i], a[m])) m = i;
    ct.parent[m] = par;
    ct.left[m] = build(a, l, m, m, ct, cmp);
    ct.right[m] = build(a, m + 1, r, m, ct, cmp);
    return m;
}

template <class Cmp>
void check(const vector<int>& a, Cmp cmp) {
    int n = (int)a.size();
    CartesianTree expect{-1, vector<int>(n, -1), vector<int>(n, -1), vector<int>(n, -1)};
    expect.root = build(a, 0, n, -1, expect, cmp);
    CartesianTree got = cartesian_tree(a, cmp);
    CHECK_EQ(got.root, expect.root);
    CHECK_EQ(got.parent, expect.parent);
    CHECK_EQ(got.left, expect.left);
    CHECK_EQ(got.right, expect.right);
}

int main() {
    for (long long it = 0; it < test::iters(5000); it++) {
        int n = test::rand_int(0, 30), v = test::rand_int(0, 1) ? 3 : 1000;
        auto a = test::rand_vec(n, 0, v);
        check(a, less<int>());
        check(a, greater<int>());
    }
    test::pass();
}
