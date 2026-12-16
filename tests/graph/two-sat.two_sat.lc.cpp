// problem: https://judge.yosupo.jp/problem/two_sat
#include <bits/stdc++.h>
using namespace std;
#include "graph/two-sat.h"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string p, cnf;
    int n, m;
    cin >> p >> cnf >> n >> m;
    TwoSat ts(n);
    for (int i = 0; i < m; i++) {
        int a, b, zero;
        cin >> a >> b >> zero;
        ts.either(abs(a) - 1, a > 0, abs(b) - 1, b > 0);
    }
    if (!ts.solve()) {
        cout << "s UNSATISFIABLE\n";
        return 0;
    }
    cout << "s SATISFIABLE\nv";
    for (int i = 0; i < n; i++) cout << ' ' << (ts.value[i] ? i + 1 : -(i + 1));
    cout << " 0\n";
}
