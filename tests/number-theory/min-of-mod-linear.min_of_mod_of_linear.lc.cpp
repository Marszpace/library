// problem: https://judge.yosupo.jp/problem/min_of_mod_of_linear
#include <bits/stdc++.h>
using namespace std;
#include "number-theory/min-of-mod-linear.h"

int main() {
    int t;
    scanf("%d", &t);
    while (t--) {
        long long n, m, a, b;
        scanf("%lld %lld %lld %lld", &n, &m, &a, &b);
        printf("%lld\n", mod_linear_min(n, m, a, b));
    }
}
