// problem: https://judge.yosupo.jp/problem/enumerate_quotients
#include <bits/stdc++.h>
using namespace std;
#include "number-theory/floor-div.h"

int main() {
    long long n;
    cin >> n;
    auto blocks = quotient_blocks(n);
    // Blocks give decreasing quotients; the problem wants them ascending.
    cout << blocks.size() << '\n';
    string out;
    for (int i = (int)blocks.size() - 1; i >= 0; i--) {
        out += to_string(blocks[i][0]);
        out += i ? ' ' : '\n';
    }
    cout << out;
}
