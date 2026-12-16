#include "test-utils.h"
#include "misc/ternary-search.h"

int main() {
    for (long long it = 0; it < test::iters(20000); it++) {
        // Strictly decreasing, then a flat bottom, then strictly increasing.
        int n = test::rand_int(1, 40);
        int a = test::rand_int(0, n - 1), b = test::rand_int(a, n - 1);
        vector<long long> f(n);
        long long base = test::rand_int(-100, 100);
        f[a] = base;
        for (int i = a - 1; i >= 0; i--) f[i] = f[i + 1] + test::rand_int(1, 5);
        for (int i = a + 1; i <= b; i++) f[i] = base;
        for (int i = b + 1; i < n; i++) f[i] = f[i - 1] + test::rand_int(1, 5);
        int off = test::rand_int(-20, 20);  // shift the domain to [off, off + n)
        long long x = ternary_search_min(off, off + n, [&](int i) { return f[i - off]; });
        CHECK(x >= off && x < off + n);
        CHECK_EQ(f[x - off], *min_element(f.begin(), f.end()));
    }
    for (long long it = 0; it < test::iters(2000); it++) {
        double c = test::rand_real(-100, 100), k = test::rand_real(0.1, 10);
        int calls = 0;
        double x = golden_section_min(-1000.0, 1000.0, [&](double v) { calls++; return k * (v - c) * (v - c) + 3; });
        CHECK_MSG(fabs(x - c) < 1e-6, to_string(x) + " vs " + to_string(c));
        CHECK_EQ(calls, 202);
        // Non-smooth unimodal function.
        double y = golden_section_min(-1000.0, 1000.0, [&](double v) { return fabs(v - c); });
        CHECK(fabs(y - c) < 1e-6);
    }
    test::pass();
}
