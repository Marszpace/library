// problem: https://judge.yosupo.jp/problem/lyndon_factorization
#include <bits/stdc++.h>
using namespace std;
#include "string/lyndon.h"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    cin >> s;
    auto cuts = lyndon_factorization(s);
    for (size_t i = 0; i < cuts.size(); i++) cout << cuts[i] << (i + 1 < cuts.size() ? ' ' : '\n');
}
