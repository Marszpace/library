// problem: https://judge.yosupo.jp/problem/matrix_rank_mod_2
#include <bits/stdc++.h>
using namespace std;
#include "math/gauss-mod2.h"

static char buf[1 << 24 | 16];

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    if (n == 0 || m == 0) {
        printf("0\n");
        return 0;
    }
    // rank(A) = rank(A^T): keep the shorter side as rows.
    bool tr = n > m;
    BitMatrix a(tr ? m : n, tr ? n : m);
    for (int i = 0; i < n; i++) {
        scanf("%s", buf);
        for (int j = 0; j < m; j++)
            if (buf[j] == '1') tr ? a.set(j, i, 1) : a.set(i, j, 1);
    }
    printf("%d\n", rank_mod2(std::move(a)));
}
