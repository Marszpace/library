// problem: https://judge.yosupo.jp/problem/manhattanmst
#include <bits/stdc++.h>
using namespace std;
#include "geometry/manhattan-mst.h"

int main() {
    int n;
    scanf("%d", &n);
    vector<Point<long long>> ps(n);
    for (auto& p : ps) scanf("%lld %lld", &p.x, &p.y);
    auto [cost, tree] = manhattan_mst(ps);
    printf("%lld\n", cost);
    for (auto [i, j] : tree) printf("%d %d\n", i, j);
}
