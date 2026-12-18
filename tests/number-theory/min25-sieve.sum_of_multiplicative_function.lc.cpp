// problem: https://judge.yosupo.jp/problem/sum_of_multiplicative_function
#include <bits/stdc++.h>
using namespace std;
#include "math/modint.h"
#include "number-theory/min25-sieve.h"
#include "number-theory/prime-counting.h"

using mint = Mint<469762049>;

int main() {
    int t;
    scanf("%d", &t);
    while (t--) {
        long long n, a_in, b_in;
        scanf("%lld %lld %lld", &n, &a_in, &b_in);
        mint a = a_in, b = b_in;
        auto cnt = lucy_prime_sums<mint>(n, [](long long v) { return mint(v - 1); },
                                         [](long long) { return mint(1); });
        auto sum = lucy_prime_sums<mint>(n, [](long long v) { return mint((__int128)v * (v + 1) / 2) - 1; },
                                         [](long long p) { return mint(p); });
        QuotientTable<mint> pf(n);
        for (long long v : pf.keys()) pf[v] = a * cnt[v] + b * sum[v];
        mint total = min25_sum(n, pf, [&](long long p, int e, long long) { return a * e + b * p; });
        printf("%u\n", total.val());
    }
}
