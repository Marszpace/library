// problem: https://judge.yosupo.jp/problem/shift_of_sampling_points_of_polynomial
#include <bits/stdc++.h>
using namespace std;
#include "math/modint.h"
#include "poly/taylor-shift.h"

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
    unsigned c;
    scanf("%d %d %u", &n, &m, &c);
    print_vec(shift_sampling_points(read_vec(n), mint(c), m));
}
