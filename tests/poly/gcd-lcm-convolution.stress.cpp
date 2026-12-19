#include "test-utils.h"
#include "math/modint.h"
#include "poly/gcd-lcm-convolution.h"

int main() {
    for (int it = 0; it < test::iters(400); it++) {
        int n = it < 20 ? it + 1 : (int)test::rand_int(1, 300);
        vector<long long> a(n + 1, 0), b(n + 1, 0);
        for (int i = 1; i <= n; i++) a[i] = test::rand_int(-100, 100), b[i] = test::rand_int(-100, 100);
        vector<long long> g(n + 1, 0), l(n + 1, 0);
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= n; j++) {
                g[gcd(i, j)] += a[i] * b[j];
                long long L = lcm((long long)i, (long long)j);
                if (L <= n) l[L] += a[i] * b[j];
            }
        CHECK(gcd_convolution(a, b) == g);
        CHECK(lcm_convolution(a, b) == l);
    }
    test::pass();
}
