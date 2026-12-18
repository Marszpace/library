// problem: https://judge.yosupo.jp/problem/sum_of_floor_of_linear
#include <bits/stdc++.h>
using namespace std;
#include "number-theory/floor-sum.h"

int main() {
    int t;
    scanf("%d", &t);
    while (t--) {
        long long n, m, a, b;
        scanf("%lld %lld %lld %lld", &n, &m, &a, &b);
        printf("%lld\n", floor_sum(n, m, a, b));
    }
}
