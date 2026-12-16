// problem: https://judge.yosupo.jp/problem/bipartitematching
#include <bits/stdc++.h>
using namespace std;
#include "flow/hopcroft-karp.h"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int l, r, m;
    cin >> l >> r >> m;
    HopcroftKarp hk(l, r);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        hk.add_edge(a, b);
    }
    cout << hk.max_matching() << '\n';
    for (int a = 0; a < l; a++) {
        if (hk.match_l[a] != -1) cout << a << ' ' << hk.match_l[a] << '\n';
    }
}
