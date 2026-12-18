// problem: https://judge.yosupo.jp/problem/eertree
#include <bits/stdc++.h>
using namespace std;
#include "string/eertree.h"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    cin >> s;
    Eertree<26, 'a'> et(s);
    // our nodes: 0 = odd root, 1 = even root, 2.. palindromes; theirs: -1, 0, 1..
    string out = to_string(et.distinct()) + '\n';
    for (int v = 2; v < (int)et.len.size(); v++) out += to_string(et.par[v] - 1) + ' ' + to_string(et.link[v] - 1) + '\n';
    for (size_t i = 0; i < s.size(); i++) out += to_string(et.suffix_node[i] - 1) + (i + 1 < s.size() ? ' ' : '\n');
    cout << out;
}
