// problem: https://judge.yosupo.jp/problem/matrix_product
#include <bits/stdc++.h>
using namespace std;
#include "math/modint.h"
#include "math/matrix.h"

using mint = Mint<998244353>;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, k;
    cin >> n >> m >> k;
    Matrix<mint> a(n, m), b(m, k);
    for (auto& row : a.a)
        for (auto& x : row) cin >> x;
    for (auto& row : b.a)
        for (auto& x : row) cin >> x;
    Matrix<mint> c = a * b;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < k; j++) cout << c[i][j] << (j + 1 < k ? ' ' : '\n');
    }
}
