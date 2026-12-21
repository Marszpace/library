#include <bits/stdc++.h>
using namespace std;
#include "dp/lis-kd.h"
#include "test-utils.h"

vector<int> brute(const vector<vector<int>>& p) {
    int n = (int)p.size();
    vector<int> ord(n), dp(n, 1);
    iota(ord.begin(), ord.end(), 0);
    sort(ord.begin(), ord.end(), [&](int i, int j) { return p[i] < p[j]; });
    for (int a = 0; a < n; a++)
        for (int b = 0; b < a; b++) {
            int i = ord[a], j = ord[b];
            bool dom = true;
            for (size_t d = 0; d < p[i].size(); d++) dom &= p[j][d] < p[i][d];
            if (dom) dp[i] = max(dp[i], dp[j] + 1);
        }
    return dp;
}

int main() {
    for (int it = 0; it < test::iters(1500); it++) {
        int n = (int)test::rand_int(0, it % 10 ? 20 : 200), k = (int)test::rand_int(1, 4);
        int hi = it % 2 ? 4 : 1000;
        vector<vector<int>> p(n, vector<int>(k));
        for (auto& pt : p)
            for (auto& x : pt) x = (int)test::rand_int(0, hi);
        if (it % 5 == 0 && n > 1) p[1] = p[0];  // duplicate point
        vector<int> got = chain_lengths_kd(p), want = brute(p);
        CHECK((got == want));
        if (k == 2) {
            vector<int> xs(n), ys(n);
            for (int i = 0; i < n; i++) xs[i] = p[i][0], ys[i] = p[i][1];
            int best = n ? *max_element(want.begin(), want.end()) : 0;
            CHECK_EQ(longest_chain_2d(xs, ys), best);
        }
    }
    // a long chain: points (i, i, i)
    vector<vector<int>> line(500, vector<int>(3));
    for (int i = 0; i < 500; i++) line[i] = {i, i, -(-i)};
    auto dp = chain_lengths_kd(line);
    for (int i = 0; i < 500; i++) CHECK_EQ(dp[i], i + 1);
    test::pass();
}
