// problem: https://judge.yosupo.jp/problem/discrete_logarithm_mod
#include <bits/stdc++.h>
using namespace std;
#include "number-theory/discrete-log.h"

int main() {
    int t;
    scanf("%d", &t);
    while (t--) {
        unsigned long long x, y, m;
        scanf("%llu %llu %llu", &x, &y, &m);
        printf("%lld\n", discrete_log(x, y, m));
    }
}
