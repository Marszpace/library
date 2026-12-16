// problem: https://judge.yosupo.jp/problem/ordered_set
#include <bits/stdc++.h>
using namespace std;
#include "ds/ordered-set.h"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    OrderedSet<int> s;
    for (int i = 0; i < n; i++) {
        int a;
        cin >> a;
        s.insert(a);
    }
    while (q--) {
        int t, x;
        cin >> t >> x;
        if (t == 0) {
            s.insert(x);
        } else if (t == 1) {
            s.erase(x);
        } else if (t == 2) {
            cout << (x <= (int)s.size() ? *s.find_by_order(x - 1) : -1) << '\n';
        } else if (t == 3) {
            cout << s.order_of_key(x + 1) << '\n';
        } else if (t == 4) {
            auto it = s.upper_bound(x);
            cout << (it == s.begin() ? -1 : *prev(it)) << '\n';
        } else {
            auto it = s.lower_bound(x);
            cout << (it == s.end() ? -1 : *it) << '\n';
        }
    }
}
