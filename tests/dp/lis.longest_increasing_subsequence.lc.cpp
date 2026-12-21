// problem: https://judge.yosupo.jp/problem/longest_increasing_subsequence
#include <bits/stdc++.h>
using namespace std;
#include "dp/lis.h"

int main() {
    int n;
    scanf("%d", &n);
    vector<int> a(n);
    for (auto& x : a) scanf("%d", &x);
    vector<int> idx = lis(a);
    printf("%d\n", (int)idx.size());
    for (size_t i = 0; i < idx.size(); i++) printf("%d%c", idx[i], i + 1 == idx.size() ? '\n' : ' ');
}
