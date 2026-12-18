// problem: https://judge.yosupo.jp/problem/binomial_coefficient
#include <bits/stdc++.h>
using namespace std;
#include "number-theory/lucas.h"

int main() {
    int t;
    long long m;
    scanf("%d %lld", &t, &m);
    BinomialMod bm(m);
    while (t--) {
        unsigned long long n, k;
        scanf("%llu %llu", &n, &k);
        printf("%lld\n", bm(n, k));
    }
}
