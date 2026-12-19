// problem: https://judge.yosupo.jp/problem/polynomial_interpolation
#include <bits/stdc++.h>
using namespace std;
#include "math/modint.h"
#include "poly/multipoint-evaluation.h"

using mint = Mint<998244353>;

vector<mint> read_vec(int n) {
    vector<mint> v(n);
    for (auto& x : v) {
        unsigned t;
        scanf("%u", &t);
        x = t;
    }
    return v;
}

void print_vec(const vector<mint>& v) {
    for (size_t i = 0; i < v.size(); i++) printf("%u%c", v[i].val(), i + 1 == v.size() ? '\n' : ' ');
    if (v.empty()) printf("\n");
}

int main() {
    int n;
    scanf("%d", &n);
    auto x = read_vec(n), y = read_vec(n);
    print_vec(polynomial_interpolation(x, y));
}
