// problem: https://judge.yosupo.jp/problem/wildcard_pattern_matching
#include <bits/stdc++.h>
using namespace std;
#include "string/wildcard-matching.h"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s, t;
    cin >> s >> t;
    auto ok = wildcard_matching(s, t, '*');
    string out(ok.size(), '0');
    for (size_t i = 0; i < ok.size(); i++) out[i] = ok[i] ? '1' : '0';
    cout << out << '\n';
}
