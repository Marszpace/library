// problem: https://judge.yosupo.jp/problem/counting_primes
#include <bits/stdc++.h>
using namespace std;
#include "number-theory/prime-counting.h"

int main() {
    long long n;
    scanf("%lld", &n);
    printf("%lld\n", prime_count(n));
}
