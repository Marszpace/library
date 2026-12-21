// problem: https://judge.yosupo.jp/problem/inverse_matrix
#include <bits/stdc++.h>
using namespace std;
#include "math/modint.h"
#include "math/gauss-mod.h"

using mint = Mint<998244353>;

vector<vector<mint>> read_mat(int n, int m) {
    vector<vector<mint>> a(n, vector<mint>(m));
    for (auto& row : a)
        for (auto& x : row) {
            unsigned t;
            scanf("%u", &t);
            x = t;
        }
    return a;
}

void print_row(const vector<mint>& v) {
    for (size_t i = 0; i < v.size(); i++) printf("%u%c", v[i].val(), i + 1 == v.size() ? '\n' : ' ');
    if (v.empty()) printf("\n");
}

int main() {
    int n;
    scanf("%d", &n);
    auto inv = matrix_inverse(read_mat(n, n));
    if (!inv) {
        printf("-1\n");
        return 0;
    }
    for (auto& row : *inv) print_row(row);
}
