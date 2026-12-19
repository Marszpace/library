#include "test-utils.h"
#include "poly/min-plus-convolution.h"

long long rnd(long long lo, long long hi) { return test::rand_int(lo, hi); }

vector<long long> rand_convex(int n, long long lim) {
    vector<long long> d(max(0, n - 1));
    for (auto& x : d) x = rnd(-lim, lim);
    sort(d.begin(), d.end());
    vector<long long> a(n);
    a[0] = rnd(-lim, lim);
    for (int i = 1; i < n; i++) a[i] = a[i - 1] + d[i - 1];
    return a;
}

int main() {
    for (int it = 0; it < test::iters(3000); it++) {
        int n = (int)rnd(1, it % 10 ? 30 : 300), m = (int)rnd(1, it % 10 ? 30 : 300);
        long long lim = it % 2 ? 5 : (long long)1e9;  // small values force ties
        auto a = rand_convex(n, lim), b = rand_convex(m, lim);
        vector<long long> arb(m);
        for (auto& x : arb) x = rnd(-lim, lim);
        auto brute = [&](const vector<long long>& x, const vector<long long>& y) {
            vector<long long> c(x.size() + y.size() - 1, LLONG_MAX);
            for (size_t i = 0; i < x.size(); i++)
                for (size_t j = 0; j < y.size(); j++) c[i + j] = min(c[i + j], x[i] + y[j]);
            return c;
        };
        CHECK(min_plus_convex_convex(a, b) == brute(a, b));
        CHECK(min_plus_convex_arbitrary(a, arb) == brute(a, arb));
    }
    test::pass();
}
