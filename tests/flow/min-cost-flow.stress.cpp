#include "test-utils.h"
#include "flow/min-cost-flow.h"
#include "flow-brute.h"

using ll = long long;

// Residual graph of a flow has a negative cycle?
bool has_negative_cycle(int n, const vector<tuple<int, int, ll>>& arcs) {
    vector<ll> d(n, 0);
    for (int r = 0; r < n; r++) {
        bool ch = false;
        for (auto& [u, v, w] : arcs)
            if (d[u] + w < d[v]) d[v] = d[u] + w, ch = true;
        if (!ch) return false;
    }
    return true;
}

void test_st_flow() {
    for (long long it = 0; it < test::iters(3000); it++) {
        int n = test::rand_int(2, 7), m = test::rand_int(0, 14);
        MinCostFlow<ll, ll> mcf(n);
        vector<array<ll, 4>> es;
        vector<vector<ll>> cap(n, vector<ll>(n, 0));
        // cost = r + phi[v] - phi[u] with r >= 0: edges may be negative, cycles never are
        vector<ll> phi(n);
        for (auto& x : phi) x = it % 2 ? test::rand_int(-6LL, 6LL) : 0;
        for (int i = 0; i < m; i++) {
            int u = test::rand_int(0, n - 1), v = test::rand_int(0, n - 1);
            if (u == v) continue;
            ll c = test::rand_int(0LL, 4LL), w = test::rand_int(0LL, 8LL) + phi[v] - phi[u];
            mcf.add_edge(u, v, c, w);
            es.push_back({u, v, c, w});
            cap[u][v] += c;
        }
        int s = test::rand_int(0, n - 1), t = test::rand_int(0, n - 1);
        if (s == t) t = (s + 1) % n;
        ll limit = it % 3 ? LLONG_MAX : test::rand_int(0LL, 6LL);
        auto [f, cost] = mcf.flow(s, t, limit);
        CHECK_EQ(f, min(limit, brute::max_flow(cap, s, t)));
        vector<ll> excess(n, 0);
        ll total = 0;
        vector<tuple<int, int, ll>> arcs;
        for (int i = 0; i < (int)es.size(); i++) {
            auto [u, v, c, w] = es[i];
            ll x = mcf.edge_flow(i);
            CHECK(0 <= x && x <= c);
            excess[u] -= x, excess[v] += x, total += x * w;
            if (x < c) arcs.push_back({(int)u, (int)v, w});
            if (x > 0) arcs.push_back({(int)v, (int)u, -w});
        }
        for (int v = 0; v < n; v++) CHECK_EQ(excess[v], v == s ? -f : v == t ? f : 0);
        CHECK_EQ(total, cost);
        CHECK(!has_negative_cycle(n, arcs));  // optimal for this flow value
    }
}

void test_b_flow() {
    for (long long it = 0; it < test::iters(3000); it++) {
        int n = test::rand_int(1, 4), m = test::rand_int(0, 4);
        vector<BFlowEdge<ll, ll>> es;
        for (int i = 0; i < m; i++) {
            ll lo = test::rand_int(-2LL, 2LL), hi = lo + test::rand_int(0LL, 3LL);
            es.push_back({test::rand_int(0, n - 1), test::rand_int(0, n - 1), lo, hi, test::rand_int(-5LL, 5LL)});
        }
        vector<ll> b(n, 0);
        for (auto& x : b) x = test::rand_int(-2LL, 2LL);
        // brute: enumerate every flow within the bounds
        bool feasible = false;
        ll best = LLONG_MAX;
        vector<ll> f(m);
        auto rec = [&](auto&& self, int i) -> void {
            if (i == m) {
                vector<ll> net(n, 0);
                ll cost = 0;
                for (int j = 0; j < m; j++) {
                    net[es[j].from] += f[j], net[es[j].to] -= f[j], cost += f[j] * es[j].cost;
                }
                if (net == b) feasible = true, best = min(best, cost);
                return;
            }
            for (f[i] = es[i].lower; f[i] <= es[i].upper; f[i]++) self(self, i + 1);
        };
        rec(rec, 0);
        auto res = min_cost_b_flow<ll, ll>(n, b, es);
        CHECK_EQ(res.feasible, feasible);
        if (!feasible) continue;
        CHECK_EQ(res.cost, best);
        vector<ll> net(n, 0);
        ll cost = 0;
        for (int j = 0; j < m; j++) {
            auto& e = es[j];
            ll x = res.flow[j];
            CHECK(e.lower <= x && x <= e.upper);
            net[e.from] += x, net[e.to] -= x, cost += x * e.cost;
            ll reduced = e.cost + res.potential[e.from] - res.potential[e.to];
            if (x < e.upper) CHECK(reduced >= 0);
            if (x > e.lower) CHECK(reduced <= 0);
        }
        CHECK(net == b);
        CHECK_EQ(cost, res.cost);
    }
}

// Larger instances: no brute force, but feasibility + duals certify optimality (LP duality).
void test_b_flow_certificate() {
    for (long long it = 0; it < test::iters(1000); it++) {
        int n = test::rand_int(1, 10), m = test::rand_int(0, 30);
        // Big case: |flow| <= 2e9 and |cost| <= 1e8, so the total cost (<= 30 * 2e17) fits in ll.
        ll big = it % 2 ? 5 : (ll)1e9, big_cost = it % 2 ? 5 : (ll)1e8;
        vector<BFlowEdge<ll, ll>> es;
        for (int i = 0; i < m; i++) {
            ll lo = test::rand_int(-big, big), hi = lo + test::rand_int(0LL, big);
            ll c = test::rand_int(-big_cost, big_cost);
            es.push_back({test::rand_int(0, n - 1), test::rand_int(0, n - 1), lo, hi, c});
        }
        // supplies from a random feasible flow (sometimes perturbed to be infeasible)
        vector<ll> b(n, 0);
        for (auto& e : es) {
            ll f = test::rand_int(e.lower, e.upper);
            b[e.from] += f, b[e.to] -= f;
        }
        bool perturbed = it % 5 == 0 && n >= 2;
        if (perturbed) b[0] += 1, b[1] -= 1;
        auto res = min_cost_b_flow<ll, ll>(n, b, es);
        if (!perturbed) CHECK(res.feasible);
        if (!res.feasible) continue;
        vector<ll> net(n, 0);
        for (int j = 0; j < m; j++) {
            auto& e = es[j];
            ll x = res.flow[j];
            CHECK(e.lower <= x && x <= e.upper);
            net[e.from] += x, net[e.to] -= x;
            ll reduced = e.cost + res.potential[e.from] - res.potential[e.to];
            if (x < e.upper) CHECK(reduced >= 0);
            if (x > e.lower) CHECK(reduced <= 0);
        }
        CHECK(net == b);
    }
}

int main() {
    test_st_flow();
    test_b_flow_certificate();
    test_b_flow();
    // an edge added after a flow call, negative in reduced terms (pot[1] = 10)
    MinCostFlow<ll, ll> mcf(4);
    mcf.add_edge(0, 1, 1, 10);
    mcf.add_edge(1, 2, 5, 0);
    CHECK_EQ(mcf.flow(0, 2), (pair<ll, ll>{1, 10}));
    mcf.add_edge(3, 1, 1, 0);  // reduced cost 0 + pot[3] - pot[1] = -10
    CHECK_EQ(mcf.flow(3, 2), (pair<ll, ll>{1, 0}));
    test::pass();
}
