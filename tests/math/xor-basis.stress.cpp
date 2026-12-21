#include <bits/stdc++.h>
using namespace std;
#include "math/xor-basis.h"
#include "test-utils.h"

using ull = unsigned long long;

vector<ull> span_of(const vector<ull>& vals) {
    set<ull> s{0};
    for (ull v : vals) {
        vector<ull> add;
        for (ull x : s) add.push_back(x ^ v);
        s.insert(add.begin(), add.end());
    }
    return vector<ull>(s.begin(), s.end());
}

int main() {
    for (int it = 0; it < test::iters(3000); it++) {
        int n = (int)test::rand_int(0, 10), bits = it % 4 == 0 ? 64 : (int)test::rand_int(1, 10);
        vector<ull> a(n);
        for (auto& x : a) {
            x = test::rng()();
            if (bits < 64) x &= (1ULL << bits) - 1;
            if (it % 3 == 0 && n > 1 && test::rand_int(0, 2) == 0) x = a[test::rand_int(0, n - 1)] ^ a[0];
        }
        // unweighted
        XorBasis xb;
        int indep = 0;
        for (ull x : a) indep += xb.insert(x);
        vector<ull> span = span_of(a);
        CHECK_EQ((size_t)1 << xb.dim, span.size());
        CHECK_EQ(indep, xb.dim);
        for (int q = 0; q < 10; q++) {
            ull x = test::rng()();
            if (bits < 64) x &= (1ULL << bits) - 1;
            if (q % 2 && !span.empty()) x = span[test::rand_int(0, (int)span.size() - 1)];
            CHECK_EQ(xb.contains(x), binary_search(span.begin(), span.end(), x));
            ull mx = 0, mn = ULLONG_MAX;
            for (ull s : span) mx = max(mx, x ^ s), mn = min(mn, x ^ s);
            CHECK_EQ(xb.max_xor(x), mx);
            CHECK_EQ(xb.min_xor(x), mn);
        }
        CHECK_EQ(xb.max_xor(), span.back());
        for (size_t k = 0; k < span.size(); k++) CHECK_EQ(xb.kth(k), span[k]);

        // weighted: weight = index; the vectors with weight >= L span a[L..n)
        XorBasis wb;
        for (int i = 0; i < n; i++) wb.insert(a[i], i);
        CHECK_EQ(wb.dim, xb.dim);
        for (int l = 0; l <= n; l++) {
            vector<ull> sub = span_of(vector<ull>(a.begin() + l, a.end()));
            ull x = it % 2 ? 0 : (test::rng()() & ((bits < 64) ? (1ULL << bits) - 1 : ~0ULL));
            ull mx = 0;
            for (ull s : sub) mx = max(mx, x ^ s);
            CHECK_EQ(wb.max_xor(x, l), mx);
            ull y = sub[test::rand_int(0, (int)sub.size() - 1)];
            CHECK(wb.contains(y, l));
            ull z = span[test::rand_int(0, (int)span.size() - 1)];  // may lie outside the suffix span
            CHECK_EQ(wb.contains(z, l), binary_search(sub.begin(), sub.end(), z));
        }
        // max-weight basis with random weights: best independent subset by brute force
        vector<long long> w(n);
        for (auto& x : w) x = test::rand_int(-5, 20);
        XorBasis mb;
        for (int i = 0; i < n; i++) mb.insert(a[i], w[i]);
        long long got = 0;
        for (int i = 0; i < 64; i++)
            if (mb.b[i]) got += mb.weight[i];
        long long best = LLONG_MIN;
        for (int mask = 0; mask < (1 << n); mask++) {
            if (__builtin_popcount(mask) != xb.dim) continue;
            XorBasis t;
            long long sum = 0;
            bool ok = true;
            for (int i = 0; i < n && ok; i++)
                if (mask >> i & 1) ok = t.insert(a[i]), sum += w[i];
            if (ok) best = max(best, sum);
        }
        CHECK_EQ(got, best);

        // merge
        int cut = (int)test::rand_int(0, n);
        XorBasis left, right;
        for (int i = 0; i < cut; i++) left.insert(a[i]);
        for (int i = cut; i < n; i++) right.insert(a[i]);
        left.merge(right);
        CHECK_EQ(left.dim, xb.dim);
        for (ull s : span) CHECK(left.contains(s));
    }
    // full 64-dimensional basis: kth is the identity
    XorBasis full;
    for (int i = 0; i < 64; i++) full.insert((1ULL << i) | (i ? 1ULL << (i - 1) : 0));
    CHECK_EQ(full.dim, 64);
    for (int q = 0; q < 100; q++) {
        ull k = test::rng()();
        CHECK_EQ(full.kth(k), k);
    }
    test::pass();
}
