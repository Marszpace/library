// problem: https://judge.yosupo.jp/problem/primitive_root
#include <bits/stdc++.h>
using namespace std;
#include "number-theory/primitive-root.h"

int main() {
    int q;
    scanf("%d", &q);
    while (q--) {
        unsigned long long p;
        scanf("%llu", &p);
        printf("%lld\n", primitive_root(p));
    }
}
