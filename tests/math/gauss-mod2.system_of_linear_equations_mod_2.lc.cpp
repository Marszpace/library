// problem: https://judge.yosupo.jp/problem/system_of_linear_equations_mod_2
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

void print_vec(const vector<bool>& v) {
    for (size_t j = 0; j < v.size(); j++) buf[j] = v[j] ? '1' : '0';
    buf[v.size()] = 0;
    puts(buf);
}

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    BitMatrix a = read_bits(n, m);
    scanf("%s", buf);
    vector<bool> b(n);
    for (int i = 0; i < n; i++) b[i] = buf[i] == '1';
    auto sol = solve_linear_mod2(a, b);
    if (!sol) {
        printf("-1\n");
        return 0;
    }
    printf("%d\n", (int)sol->kernel.size());
    print_vec(sol->x);
    for (auto& v : sol->kernel) print_vec(v);
}
