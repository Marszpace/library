#include "test-utils.h"
#include "math/modint.h"
#include "poly/fwht.h"

using mint = Mint<998244353>;

int main() {
    for (int it = 0; it < test::iters(600); it++) {
        int k = (int)test::rand_int(0, 9), n = 1 << k;
        int la = it % 4 ? n : (int)test::rand_int(1, n), lb = it % 4 ? n : (int)test::rand_int(1, n);
        vector<long long> a(la), b(lb);
        for (auto& x : a) x = test::rand_int(-1000, 1000);
        for (auto& x : b) x = test::rand_int(-1000, 1000);
        int len = 1;
        while (len < max(la, lb)) len <<= 1;
        vector<long long> wx(len, 0), wo(len, 0), wa(len, 0);
        for (int i = 0; i < la; i++)
            for (int j = 0; j < lb; j++) wx[i ^ j] += a[i] * b[j], wo[i | j] += a[i] * b[j], wa[i & j] += a[i] * b[j];
        CHECK(xor_convolution(a, b) == wx);
        CHECK(or_convolution(a, b) == wo);
        CHECK(and_convolution(a, b) == wa);
        vector<mint> ma(a.begin(), a.end()), mb(b.begin(), b.end());
        auto mx = xor_convolution(ma, mb);
        for (int i = 0; i < len; i++) CHECK_EQ(mx[i], mint(wx[i]));
        auto v = ma;  // transforms are inverted by their inverses
        v.resize(len);
        auto w = v;
        fwht_xor(w, false), fwht_xor(w, true);
        CHECK(w == v);
        w = v, fwht_or(w, false), fwht_or(w, true);
        CHECK(w == v);
        w = v, fwht_and(w, false), fwht_and(w, true);
        CHECK(w == v);
    }
    test::pass();
}
