// problem: https://judge.yosupo.jp/problem/partition_function
#include <bits/stdc++.h>
using namespace std;
#include "math/modint.h"
#include "math/combinatorial-sequences.h"

using mint = Mint<998244353>;

void print_row(const vector<mint>& v) {
    for (size_t i = 0; i < v.size(); i++) printf("%u%c", v[i].val(), i + 1 == v.size() ? '\n' : ' ');
    if (v.empty()) printf("\n");
}

int main() {
    int n;
    scanf("%d", &n);
    print_row(partition_numbers<mint>(n));
}
