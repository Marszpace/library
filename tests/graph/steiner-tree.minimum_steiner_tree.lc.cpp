// problem: https://judge.yosupo.jp/problem/minimum_steiner_tree
#include <bits/stdc++.h>
using namespace std;
#include "graph/steiner-tree.h"

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<tuple<int, int, long long>> edges(m);
    for (auto& [u, v, w] : edges) scanf("%d %d %lld", &u, &v, &w);
    int k;
    scanf("%d", &k);
    vector<int> term(k);
    for (int& x : term) scanf("%d", &x);
    auto st = steiner_tree(n, edges, term);
    printf("%lld %d\n", st->cost, (int)st->edges.size());
    for (size_t i = 0; i < st->edges.size(); i++) printf("%d ", st->edges[i]);
    printf("\n");
}
