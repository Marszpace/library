#include "test-utils.h"
#include "math/modint.h"
#include "math/dynamic-modint.h"
#include "math/combinatorics.h"

template <class mint>
void check(int maxn) {
    long long p = mint::mod();
    // Pascal's triangle mod p as the reference.
    int N = (int)min<long long>(maxn, p - 1);
    vector<vector<long long>> C(N + 1, vector<long long>(N + 1, 0));
    for (int n = 0; n <= N; n++) {
        C[n][0] = 1 % p;
        for (int k = 1; k <= n; k++) C[n][k] = (C[n - 1][k - 1] + C[n - 1][k]) % p;
    }
    Combinatorics<mint> comb;  // starts empty: exercises growth
    for (long long it = 0; it < test::iters(3000); it++) {
        int n = test::rand_int(0, N), k = test::rand_int(-2, N + 2);
        long long expect = (k < 0 || k > n) ? 0 : C[n][k];
        CHECK_EQ((long long)comb.binom(n, k).val(), expect);
        long long perm = (k < 0 || k > n) ? 0 : 1;
        for (int i = 0; i < k && k <= n; i++) perm = perm * (n - i) % p;
        CHECK_EQ((long long)comb.perm(n, k).val(), perm);
        if (n >= 1) CHECK((comb.inv(n) * mint(n)) == mint(1));
        CHECK(comb.fact(n) * comb.inv_fact(n) == mint(1));
        if (n + k - 1 <= N && k >= 0) {
            long long mc = n == 0 ? (k == 0) : C[n + k - 1][k];
            CHECK_EQ((long long)comb.multichoose(n, k).val(), mc);
        }
        int a = test::rand_int(0, N / 3), b = test::rand_int(0, N / 3), c = test::rand_int(0, N / 3);
        if (a + b + c <= N)
            CHECK_EQ((long long)comb.multinomial({a, b, c}).val(), C[a + b + c][a] * C[b + c][b] % p);
    }
}

int main() {
    check<Mint<998244353>>(300);
    check<Mint<1000000007>>(300);
    check<Mint<13>>(300);  // small prime: tables must stop below p
    check<Mint<2>>(300);
    DynamicMint<0>::set_mod(10007);
    check<DynamicMint<0>>(300);
    Combinatorics<Mint<998244353>> comb;
    vector<int> cat = {1, 1, 2, 5, 14, 42, 132, 429, 1430};
    for (int i = 0; i < (int)cat.size(); i++) CHECK_EQ(comb.catalan(i).val(), (unsigned)cat[i]);
    // Big precompute in one go (used by the LC test with n up to 1e7).
    Combinatorics<Mint<998244353>> big(1000000);
    CHECK(big.fact(1000000) * big.inv_fact(1000000) == 1);
    test::pass();
}
