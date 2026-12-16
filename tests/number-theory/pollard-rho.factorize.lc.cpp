// problem: https://judge.yosupo.jp/problem/factorize
#include <bits/stdc++.h>
using namespace std;
#include "number-theory/pollard-rho.h"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int q;
    cin >> q;
    while (q--) {
        ull a;
        cin >> a;
        auto f = factorize(a);
        cout << f.size();
        for (ull p : f) cout << ' ' << p;
        cout << '\n';
    }
}
