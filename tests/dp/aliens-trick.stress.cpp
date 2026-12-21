#include <bits/stdc++.h>
using namespace std;
#include "dp/aliens-trick.h"
#include "test-utils.h"

using ll = long long;

int main() {
    for (int it = 0; it < test::iters(1500); it++) {
        int n = (int)test::rand_int(1, it % 10 ? 10 : 40);
        vector<ll> a(n), pre(n + 1, 0);
        for (auto& x : a) x = test::rand_int(0, it % 3 ? 10 : 1);
        for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + a[i];
        auto cost = [&](int j, int i) { return (pre[i] - pre[j]) * (pre[i] - pre[j]); };
        // exact g(k) for every k
        const ll INF = LLONG_MAX / 4;
        vector<vector<ll>> g(n + 1, vector<ll>(n + 1, INF));
        g[0][0] = 0;
        for (int t = 1; t <= n; t++)
            for (int i = 1; i <= n; i++)
                for (int j = 0; j < i; j++)
                    if (g[t - 1][j] < INF) g[t][i] = min(g[t][i], g[t - 1][j] + cost(j, i));
        int calls = 0;
        auto solve = [&](ll lambda) {
            calls++;
            vector<pair<ll, ll>> dp(n + 1, {INF, 0});  // (value, count), lexicographic min
            dp[0] = {0, 0};
            for (int i = 1; i <= n; i++)
                for (int j = 0; j < i; j++) {
                    pair<ll, ll> cand{dp[j].first + cost(j, i) + lambda, dp[j].second + 1};
                    dp[i] = min(dp[i], cand);
                }
            return dp[n];
        };
        ll big = pre[n] * pre[n] + 1;
        for (int k = 1; k <= n; k++) {
            calls = 0;
            CHECK_EQ(aliens_trick(k, -big, big, solve), g[k][n]);
            CHECK(calls <= 2 + (int)ceil(log2(2.0 * big + 1)));
        }
    }
    // negative range: the midpoint must not leave [lo, hi]
    auto solve = [](ll lambda) { return pair<ll, ll>{lambda, lambda <= -5 ? 1 : 0}; };
    CHECK_EQ(aliens_trick(0, -10, -1, solve), -4);  // smallest lambda with count <= 0 is -4
    test::pass();
}
