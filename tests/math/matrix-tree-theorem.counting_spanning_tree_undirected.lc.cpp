// problem: https://judge.yosupo.jp/problem/counting_spanning_tree_undirected
#include <bits/stdc++.h>
using namespace std;
#include "math/modint.h"
#include "math/matrix-tree-theorem.h"

using mint = Mint<998244353>;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<pair<int, int>> e(m);
    for (auto& [u, v] : e) scanf("%d %d", &u, &v);
    printf("%u\n", count_spanning_trees<mint>(n, e).val());
}
