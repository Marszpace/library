// problem: https://judge.yosupo.jp/problem/montmort_number_mod
#include <bits/stdc++.h>
using namespace std;
#include "math/dynamic-modint.h"
#include "math/combinatorial-sequences.h"

using dmint = DynamicMint<0>;

int main() {
    int n;
    unsigned m;
    scanf("%d %u", &n, &m);
    dmint::set_mod(m);
    auto d = derangements<dmint>(n);
    for (int i = 1; i <= n; i++) printf("%u%c", d[i].val(), i == n ? '\n' : ' ');
}
