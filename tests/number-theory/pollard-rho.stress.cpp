#include "test-utils.h"
#include "number-theory/pollard-rho.h"

void check_factorization(ull n) {
    auto f = factorize(n);
    CHECK(is_sorted(f.begin(), f.end()));
    unsigned __int128 prod = 1;
    for (ull p : f) {
        CHECK_MSG(is_prime(p), to_string(n));
        prod *= p;
    }
    CHECK_MSG(n == 0 ? f.empty() : prod == n, to_string(n));
}

vector<ull> naive_factorize(ull n) {
    vector<ull> res;
    for (ull d = 2; d * d <= n; d++) {
        while (n % d == 0) res.push_back(d), n /= d;
    }
    if (n > 1) res.push_back(n);
    return res;
}

int main() {
    for (ull n = 0; n <= 20000; n++) {
        CHECK_MSG(factorize(n) == naive_factorize(n), to_string(n));
        if (n == 0) continue;
        vector<ull> divs;
        for (ull d = 1; d <= n; d++) {
            if (n % d == 0) divs.push_back(d);
        }
        if (n <= 3000) CHECK_MSG(divisors(n) == divs, to_string(n));
    }
    CHECK(divisors(0).empty());
    for (long long it = 0; it < test::iters(300); it++) {
        ull n = test::rand_int(1ULL, 1000000000000ULL);
        CHECK_MSG(factorize(n) == naive_factorize(n), to_string(n));
    }
    for (long long it = 0; it < test::iters(300); it++) check_factorization(test::rand_int(1ULL, ~0ULL));
    // Hard cases: semiprimes with two large factors, prime powers, smooth numbers.
    vector<ull> big;
    for (ull x = (1ULL << 32) - 1; big.size() < 30; x--) {
        if (is_prime(x)) big.push_back(x);
    }
    for (int i = 0; i < 60; i++) {
        ull p = big[test::rand_int(0, 29)], q = big[test::rand_int(0, 29)];
        CHECK_EQ(factorize(p * q), (p < q ? vector<ull>{p, q} : vector<ull>{q, p}));
    }
    ull p1 = 1000003, p2 = 999983;
    CHECK_EQ(factorize(p1 * p1 * p1), (vector<ull>{p1, p1, p1}));
    CHECK_EQ(factorize(p1 * p2 * p1), (vector<ull>{p2, p1, p1}));
    CHECK_EQ(factorize(1ULL << 63), vector<ull>(63, 2));
    CHECK_EQ(factorize(18446744073709551557ULL), vector<ull>{18446744073709551557ULL});
    check_factorization(~0ULL);
    check_factorization(1000000000000000000ULL);
    check_factorization(4611686014132420609ULL);  // (2^31 - 1)^2
    CHECK_EQ(prime_factor_counts(360), (vector<pair<ull, int>>{{2, 3}, {3, 2}, {5, 1}}));
    CHECK_EQ(divisors(963761198400ULL).size(), (size_t)6720);  // highly composite
    test::pass();
}
