#include <bits/stdc++.h>
using namespace std;
#include "dp/lis.h"
#include "test-utils.h"

int brute(const vector<int>& a, bool strict) {
    int n = (int)a.size(), best = 0;
    vector<int> dp(n, 1);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++)
            if (strict ? a[j] < a[i] : a[j] <= a[i]) dp[i] = max(dp[i], dp[j] + 1);
        best = max(best, dp[i]);
    }
    return best;
}

int main() {
    for (int it = 0; it < test::iters(5000); it++) {
        int n = (int)test::rand_int(0, it % 10 ? 12 : 300);
        int hi = it % 3 == 0 ? 3 : 1000000;
        vector<int> a(n);
        for (auto& x : a) x = (int)test::rand_int(-hi, hi);
        for (bool strict : {true, false}) {
            vector<int> idx = lis(a, strict);
            CHECK_EQ((int)idx.size(), brute(a, strict));
            for (size_t i = 0; i < idx.size(); i++) {
                CHECK(0 <= idx[i] && idx[i] < n);
                if (i) {
                    CHECK(idx[i - 1] < idx[i]);
                    CHECK(strict ? a[idx[i - 1]] < a[idx[i]] : a[idx[i - 1]] <= a[idx[i]]);
                }
            }
        }
    }
    vector<long long> inc{1, 2, 3}, same{5, 5, 5};
    CHECK_EQ(lis(inc).size(), (size_t)3);
    CHECK_EQ(lis(same).size(), (size_t)1);
    CHECK_EQ(lis(same, false).size(), (size_t)3);
    test::pass();
}
