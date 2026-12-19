// problem: https://judge.yosupo.jp/problem/kth_term_of_linearly_recurrent_sequence
#include <bits/stdc++.h>
using namespace std;
#include "math/modint.h"
#include "poly/bostan-mori.h"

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
    int d;
    unsigned long long k;
    scanf("%d %llu", &d, &k);
    auto a = read_vec(d), c = read_vec(d);
    printf("%u\n", linear_recurrence_kth(a, c, k).val());
}
