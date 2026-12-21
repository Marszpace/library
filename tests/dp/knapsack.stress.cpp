#include <bits/stdc++.h>
using namespace std;
#include "dp/knapsack.h"
#include "test-utils.h"

using ll = long long;

int main() {
    for (int it = 0; it < test::iters(2000); it++) {
        // bounded knapsack vs 0/1 knapsack over expanded copies
        int n = (int)test::rand_int(0, 6), cap = (int)test::rand_int(0, 60);
        vector<ll> w(n), v(n), c(n);
        for (int i = 0; i < n; i++) {
            w[i] = test::rand_int(0, it % 2 ? 8 : 70);
            v[i] = test::rand_int(-5, 30);
            c[i] = test::rand_int(0, 6);
        }
        vector<ll> want(cap + 1, 0);
        for (int i = 0; i < n; i++)
            for (ll t = 0; t < c[i]; t++)
                for (int x = cap; x >= w[i]; x--) want[x] = max(want[x], want[x - w[i]] + v[i]);
        CHECK((bounded_knapsack(w, v, c, cap) == want));

        // subset sums vs set DP (many duplicates)
        int m = (int)test::rand_int(0, it % 10 ? 15 : 200), cap2 = (int)test::rand_int(0, it % 10 ? 200 : 3000);
        vector<int> ws(m);
        int hi = (int)test::rand_int(0, 40);
        for (auto& x : ws) x = (int)test::rand_int(0, hi);
        vector<char> reach(cap2 + 1, 0);
        reach[0] = 1;
        for (int x : ws)
            for (int s = cap2; s >= x; s--) reach[s] |= reach[s - x];
        vector<bool> got = subset_sums(ws, cap2);
        CHECK_EQ((int)got.size(), cap2 + 1);
        for (int s = 0; s <= cap2; s++) CHECK_EQ((int)got[s], (int)reach[s]);

        // by value vs subset enumeration
        int k = (int)test::rand_int(0, 12);
        vector<ll> wk(k), vk(k);
        for (int i = 0; i < k; i++) wk[i] = test::rand_int(1, 1000000000), vk[i] = test::rand_int(0, 50);
        ll capk = test::rand_int(0LL, 4000000000LL), best = 0;
        if (it % 2) {  // capacity exactly the weight of some subset
            capk = 0;
            for (int i = 0; i < k; i++)
                if (test::rand_int(0, 1)) capk += wk[i];
        }
        for (int mask = 0; mask < (1 << k); mask++) {
            ll sw = 0, sv = 0;
            for (int i = 0; i < k; i++)
                if (mask >> i & 1) sw += wk[i], sv += vk[i];
            if (sw <= capk) best = max(best, sv);
        }
        CHECK_EQ(knapsack_by_value(wk, vk, capk), best);
    }
    // big counts: one item with a huge count is still O(cap)
    vector<ll> best = bounded_knapsack({3}, {5}, {1000000000000LL}, 100);
    CHECK_EQ(best[100], 33 * 5LL);
    vector<bool> ok = subset_sums(vector<int>(100000, 7), 1000);
    for (int s = 0; s <= 1000; s++) CHECK_EQ((bool)ok[s], s % 7 == 0);
    test::pass();
}
