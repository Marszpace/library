#include "test-utils.h"
#include "flow/max-closure.h"

using ll = long long;

int main() {
    CHECK_EQ(max_weight_closure<ll>({}, {}).first, 0LL);
    for (long long it = 0; it < test::iters(3000); it++) {
        int n = test::rand_int(1, 12), m = test::rand_int(0, 20);
        ll c = it % 2 ? 3 : 1000000000;
        vector<ll> w(n);
        for (auto& x : w) x = test::rand_int(-c, c);
        vector<pair<int, int>> req(m);
        for (auto& [u, v] : req) u = test::rand_int(0, n - 1), v = test::rand_int(0, n - 1);
        auto closed = [&](int mask) {
            for (auto [u, v] : req)
                if ((mask >> u & 1) && !(mask >> v & 1)) return false;
            return true;
        };
        auto weight = [&](int mask) {
            ll s = 0;
            for (int v = 0; v < n; v++)
                if (mask >> v & 1) s += w[v];
            return s;
        };
        ll best = LLONG_MIN;
        for (int mask = 0; mask < (1 << n); mask++)
            if (closed(mask)) best = max(best, weight(mask));
        auto [got, chosen] = max_weight_closure(w, req);
        CHECK_EQ(got, best);
        CHECK_EQ((int)chosen.size(), n);
        int mask = 0;
        for (int v = 0; v < n; v++) mask |= chosen[v] << v;
        CHECK(closed(mask));
        CHECK_EQ(weight(mask), best);
    }
    test::pass();
}
