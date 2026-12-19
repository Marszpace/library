// problem: https://judge.yosupo.jp/problem/pow_of_formal_power_series
#include <bits/stdc++.h>
using namespace std;
#include "math/modint.h"
#include "poly/fps.h"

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
    unsigned long long m;
    scanf("%d %llu", &n, &m);
    print_vec(fps_pow(read_vec(n), m, n));
}
