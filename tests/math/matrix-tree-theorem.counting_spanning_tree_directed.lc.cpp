// problem: https://judge.yosupo.jp/problem/counting_spanning_tree_directed
#include <bits/stdc++.h>
using namespace std;
#include "math/modint.h"
#include "math/matrix-tree-theorem.h"

using mint = Mint<998244353>;

int main() {
    int n, m, r;
    scanf("%d %d %d", &n, &m, &r);
    vector<pair<int, int>> e(m);
    for (auto& [u, v] : e) scanf("%d %d", &u, &v);
    printf("%u\n", count_arborescences<mint>(n, e, r).val());
}
