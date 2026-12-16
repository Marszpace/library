#include "test-utils.h"
#include "number-theory/sieve.h"

int main() {
    for (int n : {0, 1, 2, 3, 10, 97, 100, 2000}) {
        LinearSieve sv(n);
        vector<int> primes;
        for (int x = 2; x <= n; x++) {
            int spf = 0;
            for (int d = 2; d * d <= x && !spf; d++) {
                if (x % d == 0) spf = d;
            }
            if (!spf) spf = x, primes.push_back(x);
            CHECK_MSG(sv.spf[x] == spf, to_string(x));
            CHECK_EQ(sv.is_prime(x), spf == x);
        }
        CHECK_EQ(sv.primes, primes);
        CHECK(!sv.is_prime(0) && !sv.is_prime(1));
        auto phi = sv.phi(), mu = sv.mu();
        CHECK_EQ((int)phi.size(), n + 1);
        for (int x = 1; x <= n; x++) {
            int ph = 0;
            for (int y = 1; y <= x; y++) ph += gcd(x, y) == 1;
            CHECK_MSG(phi[x] == ph, to_string(x));
            // mu: 0 if a square divides x, else (-1)^(number of primes)
            int m = 1, y = x;
            for (int d = 2; d <= y; d++) {
                if (y % d) continue;
                y /= d, m = -m;
                if (y % d == 0) m = 0, y = 1;
            }
            CHECK_MSG(mu[x] == m, to_string(x));
            // factorize and divisors
            auto f = sv.factorize(x);
            long long prod = 1;
            for (auto [p, e] : f) {
                CHECK(sv.is_prime(p));
                for (int i = 0; i < e; i++) prod *= p;
            }
            CHECK_EQ(prod, (long long)x);
            vector<int> divs;
            for (int d = 1; d <= x; d++) {
                if (x % d == 0) divs.push_back(d);
            }
            CHECK_EQ(sv.divisors(x), divs);
        }
        // sigma (sum of divisors) through the generic interface
        auto sigma = sv.multiplicative<long long>(
            [](int p, int, int pe) { return ((long long)pe * p - 1) / (p - 1); });
        for (int x = 1; x <= n; x++) {
            long long s = 0;
            for (int d : sv.divisors(x)) s += d;
            CHECK_MSG(sigma[x] == s, to_string(x));
        }
    }
    LinearSieve big(10000000);
    CHECK_EQ(big.primes.size(), (size_t)664579);
    test::pass();
}
