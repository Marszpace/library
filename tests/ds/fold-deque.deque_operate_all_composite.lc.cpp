// problem: https://judge.yosupo.jp/problem/deque_operate_all_composite
#include <bits/stdc++.h>
using namespace std;
#include "math/modint.h"
#include "ds/monoids.h"
#include "ds/fold-deque.h"

using mint = Mint<998244353>;

// The fold must be f_front applied first: the composite is f_{back}(...f_{front}(x)).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int q;
    cin >> q;
    FoldDeque<MonoidAffine<mint>> dq;
    while (q--) {
        int t;
        cin >> t;
        if (t == 0 || t == 1) {
            mint a, b;
            cin >> a >> b;
            if (t == 0) {
                dq.push_front({a, b});
            } else {
                dq.push_back({a, b});
            }
        } else if (t == 2) {
            dq.pop_front();
        } else if (t == 3) {
            dq.pop_back();
        } else {
            mint x;
            cin >> x;
            cout << MonoidAffine<mint>::eval(dq.fold(), x) << '\n';
        }
    }
}
