// problem: https://judge.yosupo.jp/problem/consecutive_terms_of_linear_recurrent_sequence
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
    int d, m;
    unsigned long long k;
    scanf("%d %llu %d", &d, &k, &m);
    auto a = read_vec(d), c = read_vec(d);
    print_vec(linear_recurrence_terms(a, c, k, m));
}
