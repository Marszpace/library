// problem: https://judge.yosupo.jp/problem/cartesian_tree
#include <bits/stdc++.h>
using namespace std;
#include "ds/cartesian-tree.h"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n);
    for (auto& x : a) cin >> x;
    CartesianTree ct = cartesian_tree(a);
    for (int i = 0; i < n; i++) cout << (ct.parent[i] == -1 ? i : ct.parent[i]) << " \n"[i == n - 1];
}
