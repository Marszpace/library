// problem: https://judge.yosupo.jp/problem/set_xor_min
#include <bits/stdc++.h>
using namespace std;
#include "ds/binary-trie.h"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int q;
    cin >> q;
    BinaryTrie<30> tr;
    while (q--) {
        int t;
        long long x;
        cin >> t >> x;
        if (t == 0) {
            if (!tr.count(x)) tr.insert(x);
        } else if (t == 1) {
            if (tr.count(x)) tr.erase(x);
        } else {
            cout << tr.min_xor(x) << '\n';
        }
    }
}
