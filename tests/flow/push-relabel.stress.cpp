#include "test-utils.h"
#include "flow/push-relabel.h"
#include "flow/dinic.h"
#include "flow-brute.h"

int main() {
    using ll = long long;
    for (long long it = 0; it < test::iters(3000); it++) {
        int n = test::rand_int(2, 8), m = test::rand_int(0, 20);
        ll maxc = it % 2 ? 3 : (ll)1e15;
        PushRelabel<ll> mf(n);
        vector<vector<ll>> cap(n, vector<ll>(n, 0));
        vector<array<ll, 4>> es;  // u, v, cap, rev_cap
        for (int i = 0; i < m; i++) {
            int u = test::rand_int(0, n - 1), v = test::rand_int(0, n - 1);
            ll c = test::rand_int(0LL, maxc), rc = test::rand_int(0, 3) ? 0 : test::rand_int(0LL, maxc);
            mf.add_edge(u, v, c, rc);
            es.push_back({u, v, c, rc});
            if (u != v) cap[u][v] += c, cap[v][u] += rc;
        }
        int s = test::rand_int(0, n - 1), t = test::rand_int(0, n - 1);
        if (s == t) t = (s + 1) % n;
        ll f = mf.max_flow(s, t);
        CHECK_EQ(f, brute::max_flow(cap, s, t));
        // conservation and capacities
        vector<ll> excess(n, 0);
        for (int i = 0; i < m; i++) {
            auto [u, v, c, rc] = es[i];
            ll x = mf.flow(i);
            CHECK(-rc <= x && x <= c);
            excess[u] -= x, excess[v] += x;
        }
        for (int v = 0; v < n; v++) CHECK_EQ(excess[v], v == s ? -f : v == t ? f : 0);
        // min cut: s side, t not, capacity equals the flow
        auto side = mf.min_cut();
        CHECK(side[s] && !side[t]);
        ll cut = 0;
        for (int u = 0; u < n; u++)
            for (int v = 0; v < n; v++)
                if (side[u] && !side[v]) cut += cap[u][v];
        CHECK_EQ(cut, f);
        // incremental: add an edge and continue
        int u = test::rand_int(0, n - 1), v = test::rand_int(0, n - 1);
        ll c = test::rand_int(0LL, maxc);
        mf.add_edge(u, v, c);
        if (u != v) cap[u][v] += c;
        CHECK_EQ(f + mf.max_flow(s, t), brute::max_flow(cap, s, t));
    }
    // larger graphs (gap heuristic, stranded excess) against Dinic, with flow validity
    for (long long it = 0; it < test::iters(300); it++) {
        int n = test::rand_int(2, 80), m = test::rand_int(0, 400);
        PushRelabel<ll> pr(n);
        Dinic<ll> di(n);
        vector<array<ll, 3>> es;
        for (int i = 0; i < m; i++) {
            int u = test::rand_int(0, n - 1), v = test::rand_int(0, n - 1);
            ll c = test::rand_int(0LL, it % 2 ? 1LL : 1000LL);
            pr.add_edge(u, v, c), di.add_edge(u, v, c), es.push_back({u, v, c});
        }
        int s = test::rand_int(0, n - 1), t = (s + 1 + test::rand_int(0, n - 2)) % n;
        ll f = pr.max_flow(s, t);
        CHECK_EQ(f, di.max_flow(s, t));
        vector<ll> excess(n, 0);
        for (int i = 0; i < m; i++) {
            ll x = pr.flow(i);
            CHECK(0 <= x && x <= es[i][2]);
            excess[es[i][0]] -= x, excess[es[i][1]] += x;
        }
        for (int v = 0; v < n; v++) CHECK_EQ(excess[v], v == s ? -f : v == t ? f : 0);
    }
    test::pass();
}
