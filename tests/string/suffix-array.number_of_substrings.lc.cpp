// problem: https://judge.yosupo.jp/problem/number_of_substrings
#include <bits/stdc++.h>
using namespace std;
#include "string/suffix-array.h"

int main() {
    string s;
    cin >> s;
    long long n = (long long)s.size();
    SuffixArray sf(s);
    long long ans = n * (n + 1) / 2;
    for (int x : sf.lcp) ans -= x;
    cout << ans << '\n';
}
