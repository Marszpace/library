// problem: https://judge.yosupo.jp/problem/kth_root_integer
#include <bits/stdc++.h>
using namespace std;
#include "number-theory/kth-root-integer.h"

int main() {
    int t;
    scanf("%d", &t);
    while (t--) {
        unsigned long long a;
        int k;
        scanf("%llu %d", &a, &k);
        printf("%llu\n", kth_root_floor(a, k));
    }
}
