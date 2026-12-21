#include <bits/stdc++.h>
using namespace std;
#include "math/modint.h"
#include "math/dynamic-modint.h"
#include "math/combinatorial-sequences.h"
#include "test-utils.h"

using mint = Mint<998244353>;
using dmint = DynamicMint<0>;

int main() {
    const int N = 70;
    // DP tables: s(n+1,k) = s(n,k-1) - n s(n,k), S(n+1,k) = k S(n,k) + S(n,k-1)
    vector<vector<mint>> s1(N + 1, vector<mint>(N + 1, 0)), s2 = s1;
    s1[0][0] = s2[0][0] = 1;
    for (int n = 0; n < N; n++)
        for (int k = 0; k <= n + 1; k++) {
            s1[n + 1][k] = (k ? s1[n][k - 1] : mint(0)) - mint(n) * s1[n][k];
            s2[n + 1][k] = mint(k) * s2[n][k] + (k ? s2[n][k - 1] : mint(0));
        }
    for (int n = 0; n <= N; n++) {
        auto r1 = stirling1_row<mint>(n), r2 = stirling2_row<mint>(n);
        CHECK_EQ((int)r1.size(), n + 1);
        CHECK_EQ((int)r2.size(), n + 1);
        for (int k = 0; k <= n; k++) CHECK_EQ(r1[k], s1[n][k]), CHECK_EQ(r2[k], s2[n][k]);
    }
    for (int it = 0; it < test::iters(200); it++) {
        int n = (int)test::rand_int(0, N), k = (int)test::rand_int(0, N);
        auto c1 = stirling1_column<mint>(n, k), c2 = stirling2_column<mint>(n, k);
        CHECK_EQ((int)c1.size(), n + 1);
        for (int i = 0; i <= n; i++) CHECK_EQ(c1[i], s1[i][k]), CHECK_EQ(c2[i], s2[i][k]);
    }
    // Bell = row sums of S
    auto bell = bell_numbers<mint>(N);
    for (int n = 0; n <= N; n++) {
        mint sum = 0;
        for (int k = 0; k <= n; k++) sum += s2[n][k];
        CHECK_EQ(bell[n], sum);
    }
    CHECK_EQ(bell_numbers<mint>(0).size(), (size_t)1);
    // Bernoulli: sum_{j<=m} C(m+1, j) B_j = 0 for m >= 1; B_1 = -1/2
    auto ber = bernoulli_numbers<mint>(N);
    CHECK_EQ(ber[0], mint(1));
    CHECK_EQ(ber[1], -mint(2).inv());
    for (int m = 1; m <= N - 1; m++) {
        mint sum = 0, binom = 1;  // C(m+1, j)
        for (int j = 0; j <= m; j++) {
            sum += binom * ber[j];
            binom = binom * mint(m + 1 - j) / mint(j + 1);
        }
        CHECK_EQ(sum, mint(0));
    }
    // partitions by coin DP
    int P = 400;
    vector<mint> part(P + 1, 0);
    part[0] = 1;
    for (int c = 1; c <= P; c++)
        for (int v = c; v <= P; v++) part[v] += part[v - c];
    CHECK((partition_numbers<mint>(P) == part));
    CHECK((partition_numbers<mint>(0) == vector<mint>{1}));
    CHECK_EQ(partition_numbers<mint>(100)[100], mint(190569292));
    // derangements exactly, then modulo composites
    vector<long long> der(21);
    der[0] = 1, der[1] = 0;
    for (int i = 2; i <= 20; i++) der[i] = (i - 1) * (der[i - 1] + der[i - 2]);
    for (unsigned m : {1u, 2u, 12u, 1000000000u, 998244353u}) {
        dmint::set_mod(m);
        auto d = derangements<dmint>(20);
        for (int i = 0; i <= 20; i++) CHECK_EQ(d[i].val(), (unsigned)(der[i] % m));
    }
    // q-binomials against the q-Pascal rule [n,k] = [n-1,k-1] + q^k [n-1,k]
    for (unsigned p : {2u, 3u, 7u, 13u, 101u, 998244353u}) {
        dmint::set_mod(p);
        for (int rep = 0; rep < 6; rep++) {
            unsigned qv = rep == 0 ? 0 : rep == 1 ? 1 : (unsigned)test::rand_int(0, (int)min(p - 1, 1000000u));
            dmint q = qv;
            int limit = (int)min<unsigned>(p, 60);
            vector<vector<dmint>> t(limit, vector<dmint>(limit, dmint(0)));
            for (int n = 0; n < limit; n++) {
                t[n][0] = 1;
                for (int k = 1; k <= n; k++) t[n][k] = t[n - 1][k - 1] + q.pow(k) * (k <= n - 1 ? t[n - 1][k] : dmint(0));
            }
            QBinomial<dmint> qb(limit, q);
            for (int n = 0; n < limit; n++)
                for (int k = 0; k < limit; k++) CHECK_EQ(qb(n, k).val(), (k <= n ? t[n][k] : dmint(0)).val());
            CHECK_EQ(qb(3, -1).val(), 0u);
        }
    }
    test::pass();
}
