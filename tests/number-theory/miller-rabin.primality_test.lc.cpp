// problem: https://judge.yosupo.jp/problem/primality_test
#include <bits/stdc++.h>
using namespace std;
#include "number-theory/miller-rabin.h"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int q;
    cin >> q;
    while (q--) {
        ull n;
        cin >> n;
        cout << (is_prime(n) ? "Yes" : "No") << '\n';
    }
}
