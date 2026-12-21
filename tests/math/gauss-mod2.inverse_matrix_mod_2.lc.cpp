// problem: https://judge.yosupo.jp/problem/inverse_matrix_mod_2
#include <bits/stdc++.h>
using namespace std;
#include "math/gauss-mod2.h"

static char buf[1 << 24 | 16];

BitMatrix read_bits(int n, int m) {
    BitMatrix a(n, m);
    for (int i = 0; i < n; i++) {
        if (m == 0) continue;
        scanf("%s", buf);
        for (int j = 0; j < m; j++)
            if (buf[j] == '1') a.set(i, j, 1);
    }
    return a;
}

void print_bits(const BitMatrix& a) {
    for (int i = 0; i < a.n; i++) {
        for (int j = 0; j < a.m; j++) buf[j] = a.get(i, j) ? '1' : '0';
        buf[a.m] = 0;
        puts(buf);
    }
}

int main() {
    int n;
    scanf("%d", &n);
    auto inv = inverse_mod2(read_bits(n, n));
    if (!inv) printf("-1\n");
    else print_bits(*inv);
}
