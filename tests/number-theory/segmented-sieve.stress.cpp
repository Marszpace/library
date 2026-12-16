#include "test-utils.h"
#include "number-theory/segmented-sieve.h"

int main() {
    const int N = 300000;
    vector<char> sieve(N + 1, true);
    sieve[0] = sieve[1] = false;
    for (int i = 2; i <= N; i++) {
        if (sieve[i]) {
            for (long long j = (long long)i * i; j <= N; j += i) sieve[j] = false;
        }
    }
    auto expect = [&](long long lo, long long hi) {
        vector<long long> res;
        for (long long x = max(lo, 0LL); x < hi; x++) {
            if (sieve[x]) res.push_back(x);
        }
        return res;
    };
    for (int n = -1; n <= 200; n++) {
        auto ps = primes_up_to(n);
        auto ex = expect(0, n + 1);
        CHECK_EQ(vector<long long>(ps.begin(), ps.end()), ex);
    }
    for (long long it = 0; it < test::iters(100); it++) {
        int n = test::rand_int(0, N);
        auto ps = primes_up_to(n);
        CHECK_EQ(vector<long long>(ps.begin(), ps.end()), expect(0, n + 1));
        long long lo = test::rand_int(-5, N), hi = test::rand_int(lo, (long long)N + 1);
        CHECK_EQ(primes_in_range(lo, hi), expect(lo, hi));
    }
    // Squares of primes straddling block boundaries and large ranges.
    CHECK_EQ(primes_up_to(100000000).size(), (size_t)5761455);
    auto big = primes_in_range(1000000000000LL, 1000000001000LL);
    CHECK_EQ(big.size(), (size_t)37);  // pi(1e12 + 1000) - pi(1e12)
    CHECK_EQ(big.front(), 1000000000039LL);
    CHECK(primes_in_range(4, 5).empty());
    CHECK_EQ(primes_in_range(2, 3), vector<long long>{2});
    test::pass();
}
