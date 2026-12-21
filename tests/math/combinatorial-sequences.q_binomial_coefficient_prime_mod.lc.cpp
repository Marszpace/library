// problem: https://judge.yosupo.jp/problem/q_binomial_coefficient_prime_mod
#include <bits/stdc++.h>
using namespace std;
#include "math/dynamic-modint.h"
#include "math/combinatorial-sequences.h"

using dmint = DynamicMint<0>;

int main() {
    int t;
    unsigned m, q;
    scanf("%d %u %u", &t, &m, &q);
    dmint::set_mod(m);
    vector<pair<int, int>> qs(t);
    int limit = 1;
    for (auto& [n, k] : qs) scanf("%d %d", &n, &k), limit = max(limit, n + 1);
    QBinomial<dmint> qb(limit, dmint(q));
    for (auto [n, k] : qs) printf("%u\n", qb(n, k).val());
}
