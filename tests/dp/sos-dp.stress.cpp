#include <bits/stdc++.h>
using namespace std;
#include "dp/sos-dp.h"
#include "test-utils.h"

using ll = long long;

int main() {
    for (int it = 0; it < test::iters(500); it++) {
        int k = (int)test::rand_int(0, 9), n = 1 << k;
        vector<ll> a(n);
        for (auto& x : a) x = test::rand_int(-100, 100);
        vector<ll> sub(n, 0), sup(n, 0), sub_max(n, LLONG_MIN);
        for (int s = 0; s < n; s++)
            for (int t = 0; t < n; t++) {
                if ((t & s) == t) sub[s] += a[t], sub_max[s] = max(sub_max[s], a[t]);
                if ((t & s) == s) sup[s] += a[t];
            }
        auto z = a;
        subset_zeta(z);
        CHECK((z == sub));
        subset_mobius(z);
        CHECK((z == a));
        auto u = a;
        superset_zeta(u);
        CHECK((u == sup));
        superset_mobius(u);
        CHECK((u == a));
        auto m = a;
        subset_zeta(m, [](ll x, ll y) { return max(x, y); });
        CHECK((m == sub_max));
    }
    test::pass();
}
