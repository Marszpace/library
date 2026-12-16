// problem: https://judge.yosupo.jp/problem/enumerate_primes
#include <bits/stdc++.h>
using namespace std;
#include "number-theory/segmented-sieve.h"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, a, b;
    cin >> n >> a >> b;
    auto ps = primes_up_to(n);
    int pi = (int)ps.size();
    vector<int> out;
    for (int i = b; i < pi; i += a) out.push_back(ps[i]);
    cout << pi << ' ' << out.size() << '\n';
    for (size_t i = 0; i < out.size(); i++) cout << out[i] << (i + 1 < out.size() ? ' ' : '\n');
    if (out.empty()) cout << '\n';
}
