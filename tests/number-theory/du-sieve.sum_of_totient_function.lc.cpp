// problem: https://judge.yosupo.jp/problem/sum_of_totient_function
#include <bits/stdc++.h>
using namespace std;
#include "math/modint.h"
#include "number-theory/du-sieve.h"

using mint = Mint<998244353>;

int main() {
    long long n;
    scanf("%lld", &n);
    printf("%u\n", totient_prefix<mint>(n)[n].val());
}
