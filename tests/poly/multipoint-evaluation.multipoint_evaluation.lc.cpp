// problem: https://judge.yosupo.jp/problem/multipoint_evaluation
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
    int n, m;
    scanf("%d %d", &n, &m);
    auto c = read_vec(n), p = read_vec(m);
    print_vec(multipoint_evaluation(c, p));
}
