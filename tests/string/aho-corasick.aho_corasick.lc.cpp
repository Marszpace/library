// problem: https://judge.yosupo.jp/problem/aho_corasick
#include <bits/stdc++.h>
using namespace std;
#include "string/aho-corasick.h"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    AhoCorasick<26, 'a'> ac;
    for (int i = 0; i < n; i++) {
        string s;
        cin >> s;
        ac.insert(s);
    }
    ac.build();
    int nodes = (int)ac.parent.size();
    string out = to_string(nodes) + '\n';
    for (int v = 1; v < nodes; v++) out += to_string(ac.parent[v]) + ' ' + to_string(ac.link[v]) + '\n';
    for (int i = 0; i < n; i++) out += to_string(ac.node_of[i]) + (i + 1 < n ? ' ' : '\n');
    cout << out;
}
