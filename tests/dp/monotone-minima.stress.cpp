#include "test-utils.h"
#include "dp/monotone-minima.h"

long long rnd(long long lo, long long hi) { return test::rand_int(lo, hi); }

int main() {
    for (int it = 0; it < test::iters(2000); it++) {
        // Random Monge matrix: row and column offsets minus 2D prefix sums of d >= 0.
        int n = (int)rnd(0, it % 10 ? 12 : 120), m = (int)rnd(1, it % 10 ? 12 : 120);
        long long lim = it % 2 ? 2 : 1000;  // tiny weights create ties
        vector<vector<long long>> s(n + 1, vector<long long>(m + 1, 0));
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= m; j++) s[i][j] = s[i - 1][j] + s[i][j - 1] - s[i - 1][j - 1] + rnd(0, lim);
        vector<long long> ro(n), co(m);
        for (auto& x : ro) x = rnd(-1000, 1000);
        for (auto& x : co) x = rnd(-lim * n * m, lim * n * m);
        if (it % 3 == 0)  // a convex function of j - i is Monge too
            for (int j = 0; j < m; j++) co[j] = 0;
        auto f = [&](int i, int j) {
            if (it % 3 == 0) return ro[i] + (long long)(j - i) * (j - i);
            return ro[i] + co[j] - s[i + 1][j + 1];
        };
        vector<int> want(n);
        for (int i = 0; i < n; i++)
            for (int j = 1; j < m; j++)
                if (f(i, j) < f(i, want[i])) want[i] = j;
        CHECK(monotone_minima(n, m, f) == want);
        CHECK(smawk(n, m, f) == want);
    }
    test::pass();
}
