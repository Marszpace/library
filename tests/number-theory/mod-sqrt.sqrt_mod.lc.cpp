// problem: https://judge.yosupo.jp/problem/sqrt_mod
#include <bits/stdc++.h>
using namespace std;
#include "number-theory/mod-sqrt.h"

int main() {
    int t;
    scanf("%d", &t);
    while (t--) {
        unsigned long long y, p;
        scanf("%llu %llu", &y, &p);
        printf("%lld\n", mod_sqrt(y, p));
    }
}
