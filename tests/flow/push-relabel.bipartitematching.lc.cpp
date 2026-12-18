// problem: https://judge.yosupo.jp/problem/bipartitematching
#include <bits/stdc++.h>
using namespace std;
#include "flow/push-relabel.h"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int l, r, m;
    cin >> l >> r >> m;
    int s = l + r, t = s + 1;
    PushRelabel<int> mf(l + r + 2);
    vector<pair<int, int>> es(m);
    vector<int> ids(m);
    for (int i = 0; i < m; i++) {
        auto& [a, b] = es[i];
        cin >> a >> b;
        ids[i] = mf.add_edge(a, l + b, 1);
    }
    for (int a = 0; a < l; a++) mf.add_edge(s, a, 1);
    for (int b = 0; b < r; b++) mf.add_edge(l + b, t, 1);
    cout << mf.max_flow(s, t) << '\n';
    for (int i = 0; i < m; i++) {
        if (mf.flow(ids[i]) == 1) cout << es[i].first << ' ' << es[i].second << '\n';
    }
}
