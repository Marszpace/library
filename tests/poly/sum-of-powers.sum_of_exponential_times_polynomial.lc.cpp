// problem: https://judge.yosupo.jp/problem/sum_of_exponential_times_polynomial
#include <bits/stdc++.h>
using namespace std;
#include "math/modint.h"
#include "poly/sum-of-powers.h"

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
    unsigned r;
    int d;
    unsigned long long n;
    scanf("%u %d %llu", &r, &d, &n);
    printf("%u\n", sum_exp_times_poly(mint(r), powers_table<mint>(d, d), n).val());
}
