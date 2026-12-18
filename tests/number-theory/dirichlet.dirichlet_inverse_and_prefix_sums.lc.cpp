// problem: https://judge.yosupo.jp/problem/dirichlet_inverse_and_prefix_sums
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
        auto U = dirichlet_inverse_prefix(F);
        auto keys = U.keys();
        for (size_t i = 0; i < keys.size(); i++) printf("%u%c", U[keys[i]].val(), i + 1 == keys.size() ? '\n' : ' ');
    }
}
