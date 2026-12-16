// problem: https://judge.yosupo.jp/problem/queue_operate_all_composite
#include <bits/stdc++.h>
using namespace std;
#include "math/modint.h"
#include "ds/monoids.h"
#include "ds/fold-deque.h"

using mint = Mint<998244353>;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int q;
    cin >> q;
    FoldDeque<MonoidAffine<mint>> dq;
    while (q--) {
        int t;
        cin >> t;
        if (t == 0) {
            mint a, b;
            cin >> a >> b;
            dq.push_back({a, b});
        } else if (t == 1) {
            dq.pop_front();
        } else {
            mint x;
            cin >> x;
            cout << MonoidAffine<mint>::eval(dq.fold(), x) << '\n';
        }
    }
}
