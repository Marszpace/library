// problem: https://judge.yosupo.jp/problem/tetration_mod
#include <bits/stdc++.h>
using namespace std;
#include "number-theory/power-tower.h"

int main() {
    int t;
    scanf("%d", &t);
    while (t--) {
        unsigned long long a, b, m;
        scanf("%llu %llu %llu", &a, &b, &m);
        printf("%llu\n", tetration(a, b, m));
    }
}
