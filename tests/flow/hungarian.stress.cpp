#include "test-utils.h"
#include "flow/hungarian.h"

using ll = long long;

int main() {
    CHECK_EQ(hungarian(vector<vector<ll>>{}).first, 0LL);
    for (long long it = 0; it < test::iters(3000); it++) {
        int n = test::rand_int(1, 7), m = test::rand_int(n, 8);
        ll c = it % 3 == 0 ? 2 : 1000000000;  // small: many ties
        vector<vector<ll>> a(n, vector<ll>(m));
        for (auto& row : a)
            for (auto& x : row) x = test::rand_int(-c, c);
        // brute: DP over subsets of used columns
        vector<ll> dp(1 << m, LLONG_MAX);
        dp[0] = 0;
        for (int mask = 0; mask < (1 << m); mask++) {
            int i = __builtin_popcount(mask);
            if (dp[mask] == LLONG_MAX || i >= n) continue;
            for (int j = 0; j < m; j++)
                if (!(mask >> j & 1)) dp[mask | 1 << j] = min(dp[mask | 1 << j], dp[mask] + a[i][j]);
        }
        ll best = LLONG_MAX;
        for (int mask = 0; mask < (1 << m); mask++)
            if (__builtin_popcount(mask) == n) best = min(best, dp[mask]);
        auto [cost, col] = hungarian(a);
        CHECK_EQ(cost, best);
        CHECK_EQ((int)col.size(), n);
        set<int> used(col.begin(), col.end());
        CHECK_EQ((int)used.size(), n);
        ll sum = 0;
        for (int i = 0; i < n; i++) CHECK(0 <= col[i] && col[i] < m), sum += a[i][col[i]];
        CHECK_EQ(sum, best);
    }
    // floating point costs
    vector<vector<double>> d = {{4.5, 1.25, 3}, {2, 0.5, 5}, {3, 2, 2}};
    CHECK(fabs(hungarian(d).first - (1.25 + 2 + 2)) < 1e-9);
    test::pass();
}
