#include <bits/stdc++.h>
using namespace std;
#include "dp/divide-conquer-opt.h"
#include "test-utils.h"

using ll = long long;
const ll INF = numeric_limits<ll>::max();

int main() {
    for (int it = 0; it < test::iters(2000); it++) {
        int n = (int)test::rand_int(0, it % 10 ? 12 : 80), k = (int)test::rand_int(0, n + 2);
        vector<ll> a(n), pre(n + 1, 0);
        for (auto& x : a) x = test::rand_int(0, it % 3 ? 20 : 2);
        for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + a[i];
        int kind = it % 3;
        // all three satisfy the quadrangle inequality: convex functions of a segment sum
        // or of the segment length
        auto cost = [&](int j, int i) -> ll {
            ll s = pre[i] - pre[j], len = i - j;
            if (kind == 0) return s * s;
            if (kind == 1) return s * s + 7 * s + 3;
            return len * len * 2 + s;
        };
        vector<ll> best = min_partition_cost<ll>(n, k, cost);
        // brute O(k n^2)
        vector<ll> dp(n + 1, INF);
        dp[0] = 0;
        CHECK_EQ(best[0], n == 0 ? 0LL : INF);
        for (int t = 1; t <= k; t++) {
            vector<ll> nd(n + 1, INF);
            for (int i = 1; i <= n; i++)
                for (int j = 0; j < i; j++)
                    if (dp[j] != INF) nd[i] = min(nd[i], dp[j] + cost(j, i));
            dp = nd;
            CHECK_EQ(best[t], dp[n]);
        }
        // a single layer from an arbitrary finite prev is not monotone in general, but from
        // prev = 0 everywhere with a QI cost it is: nxt[i] = min_j cost(j, i)
        if (n) {
            vector<ll> prev(n + 1, 0), nxt = dc_opt_layer(prev, cost);
            CHECK_EQ(nxt[0], INF);
            for (int i = 1; i <= n; i++) {
                ll want = INF;
                for (int j = 0; j < i; j++) want = min(want, cost(j, i));
                CHECK_EQ(nxt[i], want);
            }
        }
    }
    // the point of the optimization: O(n log n) cost calls per layer, not O(n^2)
    {
        int n = 4000;
        long long calls = 0;
        auto cost = [&](int j, int i) {
            calls++;
            ll len = i - j;
            return len * len;
        };
        vector<ll> prev(n + 1);  // steep prev: the optimum is j = 0 for every i
        for (int j = 0; j <= n; j++) prev[j] = 1000000000LL * j;
        vector<ll> nxt = dc_opt_layer(prev, cost);
        for (int i = 1; i <= n; i++) CHECK_EQ(nxt[i], (ll)i * i);
        CHECK(calls <= 2LL * (n + 1) * 13);
    }
    test::pass();
}
