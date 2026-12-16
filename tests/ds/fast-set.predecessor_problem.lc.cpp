// problem: https://judge.yosupo.jp/problem/predecessor_problem
#include <bits/stdc++.h>
using namespace std;
#include "ds/fast-set.h"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    string s;
    cin >> n >> q >> s;
    FastSet fs(n);
    for (int i = 0; i < n; i++)
        if (s[i] == '1') fs.insert(i);
    while (q--) {
        int c, k;
        cin >> c >> k;
        if (c == 0) fs.insert(k);
        else if (c == 1) fs.erase(k);
        else if (c == 2) cout << fs.contains(k) << '\n';
        else if (c == 3) cout << fs.next(k) << '\n';
        else cout << fs.prev(k) << '\n';
    }
}
