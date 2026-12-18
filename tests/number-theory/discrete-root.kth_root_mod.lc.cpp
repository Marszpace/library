// problem: https://judge.yosupo.jp/problem/kth_root_mod
#include <bits/stdc++.h>
using namespace std;
#include "number-theory/discrete-root.h"

int main() {
    int t;
    scanf("%d", &t);
    while (t--) {
        unsigned long long k, y, p;
        scanf("%llu %llu %llu", &k, &y, &p);
        printf("%lld\n", kth_root_mod(k, y, p));
    }
}
