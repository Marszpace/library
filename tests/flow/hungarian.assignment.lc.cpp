// problem: https://judge.yosupo.jp/problem/assignment
#include <bits/stdc++.h>
using namespace std;
#include "flow/hungarian.h"

int main() {
    int n;
    scanf("%d", &n);
    vector<vector<long long>> a(n, vector<long long>(n));
    for (auto& row : a)
        for (auto& x : row) scanf("%lld", &x);
    auto [cost, col] = hungarian(a);
    printf("%lld\n", cost);
    for (int i = 0; i < n; i++) printf("%d%c", col[i], i + 1 < n ? ' ' : '\n');
}
