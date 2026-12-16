// problem: https://judge.yosupo.jp/problem/associative_array
#include <bits/stdc++.h>
using namespace std;
#include "misc/custom-hash.h"
#include <ext/pb_ds/assoc_container.hpp>

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int q;
    cin >> q;
    __gnu_pbds::gp_hash_table<unsigned long long, unsigned long long, CustomHash> a;
    while (q--) {
        int t;
        unsigned long long k;
        cin >> t >> k;
        if (t == 0) {
            unsigned long long v;
            cin >> v;
            a[k] = v;
        } else {
            auto it = a.find(k);
            cout << (it == a.end() ? 0 : it->second) << '\n';
        }
    }
}
