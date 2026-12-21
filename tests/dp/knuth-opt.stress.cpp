#include <bits/stdc++.h>
using namespace std;
#include "dp/knuth-opt.h"
#include "test-utils.h"

using ll = long long;

int main() {
    for (int it = 0; it < test::iters(2000); it++) {
        int n = (int)test::rand_int(0, it % 10 ? 10 : 60);
        vector<ll> a(n), pre(n + 1, 0);
        for (auto& x : a) x = test::rand_int(0, it % 3 ? 30 : 2);
        for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + a[i];
        int kind = it % 2;
        auto cost = [&](int l, int r) -> ll {
            ll s = pre[r] - pre[l];
            return kind ? s : s * s;  // merging piles; and a convex function of the sum
        };
        auto dp = knuth_interval_dp<ll>(n, cost);
        vector<vector<ll>> want(n + 1, vector<ll>(n + 1, 0));
        for (int len = 2; len <= n; len++)
            for (int l = 0; l + len <= n; l++) {
                int r = l + len;
                ll best = LLONG_MAX;
                for (int m = l + 1; m < r; m++) best = min(best, want[l][m] + want[m][r]);
                want[l][r] = best + cost(l, r);
            }
        for (int l = 0; l <= n; l++)
            for (int r = l + 1; r <= n; r++) CHECK_EQ(dp[l][r], want[l][r]);
    }
    test::pass();
}
