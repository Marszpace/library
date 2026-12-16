// problem: https://judge.yosupo.jp/problem/pow_of_matrix
#include <bits/stdc++.h>
using namespace std;
#include "math/modint.h"
#include "math/matrix.h"

using mint = Mint<998244353>;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    long long k;
    cin >> n >> k;
    Matrix<mint> a(n, n);
    for (auto& row : a.a)
        for (auto& x : row) cin >> x;
    Matrix<mint> b = a.pow(k);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) cout << b[i][j] << (j + 1 < n ? ' ' : '\n');
    }
}
