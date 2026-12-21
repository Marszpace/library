// problem: https://judge.yosupo.jp/problem/find_linear_recurrence
#include <bits/stdc++.h>
using namespace std;
#include "math/modint.h"
#include "math/berlekamp-massey.h"

using mint = Mint<998244353>;

void print_row(const vector<mint>& v) {
    for (size_t i = 0; i < v.size(); i++) printf("%u%c", v[i].val(), i + 1 == v.size() ? '\n' : ' ');
    if (v.empty()) printf("\n");
}

int main() {
    int n;
    scanf("%d", &n);
    vector<mint> a(n);
    for (auto& x : a) {
        unsigned t;
        scanf("%u", &t);
        x = t;
    }
    auto c = berlekamp_massey(a);
    printf("%d\n", (int)c.size());
    print_row(c);
}
