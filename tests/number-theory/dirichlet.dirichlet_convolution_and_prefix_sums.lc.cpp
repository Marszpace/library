// problem: https://judge.yosupo.jp/problem/dirichlet_convolution_and_prefix_sums
#include <bits/stdc++.h>
using namespace std;
#include "math/modint.h"
#include "number-theory/dirichlet.h"

using mint = Mint<998244353>;

QuotientTable<mint> read_table(long long n) {
    QuotientTable<mint> t(n);
    for (long long v : t.keys()) {
        unsigned x;
        scanf("%u", &x);
        t[v] = mint(x);
    }
    return t;
}

int main() {
    int tests;
    scanf("%d", &tests);
    while (tests--) {
        long long n;
        scanf("%lld", &n);
        auto F = read_table(n);
        auto G = read_table(n);
        auto H = dirichlet_convolution_prefix(F, G);
        auto keys = H.keys();
        for (size_t i = 0; i < keys.size(); i++) printf("%u%c", H[keys[i]].val(), i + 1 == keys.size() ? '\n' : ' ');
    }
}
