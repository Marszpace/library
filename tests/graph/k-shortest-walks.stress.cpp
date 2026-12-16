#include "test-utils.h"
#include "graph/k-shortest-walks.h"

using ll = long long;

int main() {
    for (long long it = 0; it < test::iters(2000); it++) {
        int n = test::rand_int(1, 5), m = test::rand_int(0, 9), k = test::rand_int(1, 25);
        int s = test::rand_int(0, n - 1), t = test::rand_int(0, n - 1);
        vector<tuple<int, int, ll>> edges(m);
        for (auto& [u, v, w] : edges) u = test::rand_int(0, n - 1), v = test::rand_int(0, n - 1), w = test::rand_int(1, 4);
        // Brute: weights >= 1, so walks of length <= L have at most L edges. cnt[v][len] =
        // number of walks s -> v of total weight len.
        const int L = 40;
        vector<vector<ll>> cnt(n, vector<ll>(L + 1, 0));
        cnt[s][0] = 1;
        for (int len = 0; len <= L; len++)
            for (auto& [u, v, w] : edges)
                if (len + w <= L) cnt[v][len + w] = min(cnt[v][len + w] + cnt[u][len], (ll)1e9);
        vector<ll> expect;
        for (int len = 0; len <= L && (int)expect.size() < k; len++)
            for (ll c = 0; c < cnt[t][len] && (int)expect.size() < k; c++) expect.push_back(len);
        auto got = k_shortest_walks<ll>(n, edges, s, t, k);
        // The brute force only sees walks up to length L.
        if ((int)expect.size() < k && !got.empty() && got.back() > L) continue;
        CHECK_EQ(got, expect);
    }
    // Zero-weight edges and a zero-weight cycle: infinitely many walks of length 0.
    vector<tuple<int, int, ll>> e = {{0, 1, 0}, {1, 0, 0}, {1, 2, 3}};
    CHECK_EQ(k_shortest_walks<ll>(3, e, 0, 2, 4), vector<ll>({3, 3, 3, 3}));
    CHECK_EQ(k_shortest_walks<ll>(3, e, 2, 0, 3), vector<ll>{});
    test::pass();
}
