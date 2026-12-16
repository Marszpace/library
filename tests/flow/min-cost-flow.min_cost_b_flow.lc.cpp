// problem: https://judge.yosupo.jp/problem/min_cost_b_flow
#include <bits/stdc++.h>
using namespace std;
#include "flow/min-cost-flow.h"

using i128 = __int128;

string to_str(i128 x) {
    if (x == 0) return "0";
    bool neg = x < 0;
    string s;
    for (; x != 0; x /= 10) s += char('0' + (neg ? -(x % 10) : x % 10));
    if (neg) s += '-';
    return string(s.rbegin(), s.rend());
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<long long> b(n);
    for (auto& x : b) cin >> x;
    vector<BFlowEdge<long long, i128>> es(m);
    for (auto& e : es) {
        long long c;
        cin >> e.from >> e.to >> e.lower >> e.upper >> c;
        e.cost = c;
    }
    auto res = min_cost_b_flow<long long, i128>(n, b, es);
    if (!res.feasible) {
        cout << "infeasible\n";
        return 0;
    }
    cout << to_str(res.cost) << '\n';
    for (auto p : res.potential) cout << to_str(p) << '\n';
    for (auto f : res.flow) cout << f << '\n';
}
