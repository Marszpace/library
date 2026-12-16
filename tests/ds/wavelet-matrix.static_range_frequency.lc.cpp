// problem: https://judge.yosupo.jp/problem/static_range_frequency
#include <bits/stdc++.h>
using namespace std;
#include "ds/wavelet-matrix.h"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<int> a(n);
    for (auto& x : a) cin >> x;
    WaveletMatrix<int> wm(a);
    while (q--) {
        int l, r, x;
        cin >> l >> r >> x;
        cout << wm.frequency(l, r, x) << '\n';
    }
}
