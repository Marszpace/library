// problem: https://judge.yosupo.jp/problem/matrix_det_arbitrary_mod
#include <bits/stdc++.h>
using namespace std;
#include "math/det-arbitrary-mod.h"

int main() {
    int n;
    long long m;
    scanf("%d %lld", &n, &m);
    vector<vector<long long>> a(n, vector<long long>(n));
    for (auto& row : a)
        for (auto& x : row) scanf("%lld", &x);
    printf("%lld\n", determinant_any_mod(a, m));
}
