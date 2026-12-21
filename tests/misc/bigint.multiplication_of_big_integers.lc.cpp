// problem: https://judge.yosupo.jp/problem/multiplication_of_big_integers
#include <bits/stdc++.h>
using namespace std;
#include "misc/bigint.h"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        BigInt a, b;
        cin >> a >> b;
        cout << a * b << '\n';
    }
}
