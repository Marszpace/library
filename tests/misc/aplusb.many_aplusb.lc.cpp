// problem: https://judge.yosupo.jp/problem/many_aplusb
// Smoke test for the Library Checker pipeline itself (uses no lib file).
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        unsigned long long a, b;
        cin >> a >> b;
        cout << a + b << '\n';
    }
}
