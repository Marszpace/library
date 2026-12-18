// problem: https://judge.yosupo.jp/problem/bipartitematching
#include <bits/stdc++.h>
using namespace std;
#include "flow/kuhn.h"

int main() {
    int l, r, m;
    scanf("%d %d %d", &l, &r, &m);
    Kuhn km(l, r);
    for (int i = 0; i < m; i++) {
        int a, b;
        scanf("%d %d", &a, &b);
        km.add_edge(a, b);
    }
    printf("%d\n", km.max_matching());
    for (int a = 0; a < l; a++)
        if (km.match_l[a] != -1) printf("%d %d\n", a, km.match_l[a]);
}
