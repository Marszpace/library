// problem: https://judge.yosupo.jp/problem/division_of_polynomials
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
    int n, m;
    scanf("%d %d", &n, &m);
    auto f = read_vec(n), g = read_vec(m);
    auto [q, r] = poly_divmod(f, g);
    printf("%d %d\n", (int)q.size(), (int)r.size());
    print_vec(q);
    print_vec(r);
}
