// problem: https://judge.yosupo.jp/problem/zalgorithm
#include <bits/stdc++.h>
using namespace std;
#include "string/z-function.h"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    cin >> s;
    auto z = z_function(s);
    for (size_t i = 0; i < z.size(); i++) cout << z[i] << (i + 1 < z.size() ? ' ' : '\n');
}
