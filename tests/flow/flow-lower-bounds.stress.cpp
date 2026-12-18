#include "test-utils.h"
#include "flow/flow-lower-bounds.h"

using ll = long long;

int main() {
    for (long long it = 0; it < test::iters(3000); it++) {
        int n = test::rand_int(2, 5), m = test::rand_int(0, 6);
        vector<array<ll, 4>> es(m);  // u, v, lo, hi
        LowerBoundFlow<ll> lb(n);
        for (auto& [u, v, lo, hi] : es) {
            u = test::rand_int(0, n - 1), v = test::rand_int(0, n - 1);  // loops allowed
            lo = test::rand_int(0, 2), hi = lo + test::rand_int(0, 2);
            lb.add_edge((int)u, (int)v, lo, hi);
        }
        int s = test::rand_int(0, n - 1), t = (s + 1 + test::rand_int(0, n - 2)) % n;
        // brute: every integer assignment within the bounds
        bool circ = false;
        ll best_max = LLONG_MIN, best_min = LLONG_MAX;
        vector<ll> f(m);
        auto rec = [&](auto&& self, int i) -> void {
            if (i == m) {
                vector<ll> net(n, 0);  // outflow - inflow
                for (int k = 0; k < m; k++) net[es[k][0]] += f[k], net[es[k][1]] -= f[k];
                bool ok = true;
                for (int v = 0; v < n; v++) ok &= net[v] == 0;
                circ |= ok;
                bool okst = true;
                for (int v = 0; v < n; v++)
                    if (v != s && v != t) okst &= net[v] == 0;
                if (okst) best_max = max(best_max, net[s]), best_min = min(best_min, net[s]);
                return;
            }
            for (f[i] = es[i][2]; f[i] <= es[i][3]; f[i]++) self(self, i + 1);
        };
        rec(rec, 0);
        auto valid = [&](bool st, ll value) {
            vector<ll> net(n, 0);
            for (int k = 0; k < m; k++) {
                ll x = lb.flow(k);
                CHECK(es[k][2] <= x && x <= es[k][3]);
                net[es[k][0]] += x, net[es[k][1]] -= x;
            }
            for (int v = 0; v < n; v++) {
                if (st && v == s) CHECK_EQ(net[v], value);
                else if (st && v == t) CHECK_EQ(net[v], -value);
                else CHECK_EQ(net[v], 0LL);
            }
        };
        CHECK_EQ(lb.circulation(), circ);
        if (circ) valid(false, 0);
        auto mx = lb.max_flow(s, t);
        CHECK_EQ(mx.has_value(), best_max != LLONG_MIN);
        if (mx) CHECK_EQ(*mx, best_max), valid(true, *mx);
        auto mn = lb.min_flow(s, t);
        CHECK_EQ(mn.has_value(), best_min != LLONG_MAX);
        if (mn) CHECK_EQ(*mn, best_min), valid(true, *mn);
    }
    test::pass();
}
