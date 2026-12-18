// problem: https://judge.yosupo.jp/problem/general_matching
#include <bits/stdc++.h>
using namespace std;
#include "flow/general-matching.h"

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    GeneralMatching gm(n);
    for (int i = 0; i < m; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        gm.add_edge(u, v);
    }
    printf("%d\n", gm.max_matching());
    for (int v = 0; v < n; v++)
        if (gm.match[v] > v) printf("%d %d\n", v, gm.match[v]);
}
