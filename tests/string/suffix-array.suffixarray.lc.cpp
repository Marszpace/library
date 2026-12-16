// problem: https://judge.yosupo.jp/problem/suffixarray
#include <bits/stdc++.h>
using namespace std;
#include "string/suffix-array.h"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    cin >> s;
    SuffixArray sf(s);
    for (size_t i = 0; i < sf.sa.size(); i++) cout << sf.sa[i] << (i + 1 < sf.sa.size() ? ' ' : '\n');
}
