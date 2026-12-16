// problem: https://judge.yosupo.jp/problem/line_add_get_min
#include <bits/stdc++.h>
using namespace std;
#include "ds/li-chao-tree.h"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    DynamicLiChaoTree<long long> lc(-1000000000, 1000000001);
    for (int i = 0; i < n + q; i++) {
        int t = 0;
        if (i >= n) cin >> t;
        long long a, b;
        if (t == 0) cin >> a >> b, lc.add_line(a, b);
        else cin >> a, cout << lc.query(a) << '\n';
    }
}
