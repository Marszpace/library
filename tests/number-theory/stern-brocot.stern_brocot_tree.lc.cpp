// problem: https://judge.yosupo.jp/problem/stern_brocot_tree
#include <bits/stdc++.h>
using namespace std;
#include "number-theory/stern-brocot.h"

int main() {
    int t;
    scanf("%d", &t);
    char cmd[32];
    while (t--) {
        scanf("%s", cmd);
        string s = cmd;
        if (s == "ENCODE_PATH") {
            long long a, b;
            scanf("%lld %lld", &a, &b);
            SbPath p = sb_encode(a, b);
            printf("%d", (int)p.size());
            for (auto [c, k] : p) printf(" %c %lld", c, k);
            printf("\n");
        } else if (s == "DECODE_PATH") {
            int k;
            scanf("%d", &k);
            SbPath p(k);
            for (auto& [c, n] : p) scanf(" %c %lld", &c, &n);
            auto [a, b] = sb_decode(p);
            printf("%lld %lld\n", a, b);
        } else if (s == "LCA") {
            long long a, b, c, d;
            scanf("%lld %lld %lld %lld", &a, &b, &c, &d);
            auto [f, g] = sb_lca(a, b, c, d);
            printf("%lld %lld\n", f, g);
        } else if (s == "ANCESTOR") {
            long long k, a, b;
            scanf("%lld %lld %lld", &k, &a, &b);
            auto r = sb_ancestor(k, a, b);
            if (r) printf("%lld %lld\n", r->first, r->second);
            else printf("-1\n");
        } else {
            long long a, b;
            scanf("%lld %lld", &a, &b);
            auto [lo, hi] = sb_range(a, b);
            printf("%lld %lld %lld %lld\n", lo.first, lo.second, hi.first, hi.second);
        }
    }
}
