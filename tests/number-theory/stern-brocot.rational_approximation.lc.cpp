// problem: https://judge.yosupo.jp/problem/rational_approximation
#include <bits/stdc++.h>
using namespace std;
#include "number-theory/stern-brocot.h"

int main() {
    int t;
    scanf("%d", &t);
    while (t--) {
        long long n, x, y;
        scanf("%lld %lld %lld", &n, &x, &y);
        long long g = gcd(x, y);
        if (x / g <= n && y / g <= n) {  // x/y itself is allowed
            printf("%lld %lld %lld %lld\n", x / g, y / g, x / g, y / g);
            continue;
        }
        auto [lo, hi] = fraction_binary_search([&](long long p, long long q) { return p * y > x * q; }, n);
        printf("%lld %lld %lld %lld\n", lo.first, lo.second, hi.first, hi.second);
    }
}
