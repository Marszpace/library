// problem: https://judge.yosupo.jp/problem/matrix_rank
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
    int n, m;
    scanf("%d %d", &n, &m);
    printf("%d\n", matrix_rank(read_mat(n, m)));
}
