// problem: https://judge.yosupo.jp/problem/binomial_coefficient_prime_mod
#include <bits/stdc++.h>
using namespace std;
#include "math/dynamic-modint.h"
#include "math/combinatorics.h"

using dmint = DynamicMint<0>;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    unsigned int m;
    cin >> t >> m;
    dmint::set_mod(m);
    vector<pair<int, int>> qs(t);
    int maxn = 0;
    for (auto& [n, k] : qs) {
        cin >> n >> k;
        maxn = max(maxn, n);
    }
    Combinatorics<dmint> comb(maxn);
    for (auto [n, k] : qs) cout << comb.binom(n, k) << '\n';
}
