// problem: https://judge.yosupo.jp/problem/line_add_get_min
#include <bits/stdc++.h>
using namespace std;
#include "ds/line-container.h"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    LineContainer<long long> hull;
    for (int i = 0; i < n + q; i++) {
        int t = 0;
        if (i >= n) cin >> t;
        long long a, b;
        if (t == 0) cin >> a >> b, hull.add(a, b);
        else cin >> a, cout << hull.query(a) << '\n';
    }
}
