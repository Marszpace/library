#include "test-utils.h"
#include "number-theory/lucas.h"
#include "number-theory/miller-rabin.h"

using ull = unsigned long long;

int main() {
    const int N = 200;  // Pascal's triangle mod m, per m
    for (long long m = 1; m <= 80; m++) {
        vector<vector<long long>> c(N + 1, vector<long long>(N + 1, 0));
        for (int n = 0; n <= N; n++) {
            c[n][0] = 1 % m;
            for (int k = 1; k <= n; k++) c[n][k] = (c[n - 1][k - 1] + c[n - 1][k]) % m;
        }
        BinomialMod bm(m);
        bool prime = is_prime(m);
        optional<LucasBinomial> lb;
        if (prime) lb.emplace(m);
        for (int n = 0; n <= N; n++)
            for (int k = 0; k <= N + 2; k++) {
                long long want = k <= n ? c[n][k] : 0;
                CHECK_EQ(bm(n, k), want);
                if (prime) CHECK_EQ((*lb)(n, k), want);
            }
    }
    for (int it = 0; it < test::iters(3000); it++) {  // big n: Pascal's rule and prime agreement
        long long m = it % 3 ? test::rand_int(1LL, 2000LL) : test::rand_int(1LL, 1000000LL);
        if (it % 7 == 0) m = 1LL << test::rand_int(0, 19);  // powers of 2 (period product = +1)
        if (it % 11 == 0) m = 27 * 25 * 49 * 4;
        BinomialMod bm(m);
        ull n = test::rng()() >> test::rand_int(0, 63);
        if (n == 0) n = 1;
        ull k = test::rng()() % (n + 1);
        if (k == 0) k = 1;
        CHECK_EQ(bm(n, k), (bm(n - 1, k - 1) + bm(n - 1, k)) % m);
        CHECK_EQ(bm(n, k), bm(n, n - k));
        CHECK_EQ(bm(n, n + 1), 0LL);
        if (m <= 100000 && is_prime(m)) CHECK_EQ(LucasBinomial(m)(n, k), bm(n, k));
        for (long long d : {2LL, 3LL, 4LL, 5LL, 8LL, 9LL})  // consistent with divisors of m
            if (m % d == 0) CHECK_EQ(bm(n, k) % d, BinomialMod(d)(n, k));
    }
    test::pass();
}
