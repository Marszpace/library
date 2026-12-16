#include "test-utils.h"
#include "number-theory/miller-rabin.h"

bool naive_is_prime(ull n) {
    if (n < 2) return false;
    for (ull d = 2; d * d <= n; d++) {
        if (n % d == 0) return false;
    }
    return true;
}

int main() {
    // Every n below 2e5 against a plain sieve.
    const int N = 200000;
    vector<char> sieve(N, true);
    sieve[0] = sieve[1] = false;
    for (int i = 2; i < N; i++) {
        if (sieve[i]) {
            for (long long j = (long long)i * i; j < N; j += i) sieve[j] = false;
        }
    }
    for (int n = 0; n < N; n++) CHECK_MSG(is_prime(n) == bool(sieve[n]), to_string(n));
    // Random n up to 1e12 against trial division.
    for (long long it = 0; it < test::iters(300); it++) {
        ull n = test::rand_int(1ULL, 1000000000000ULL) | 1;
        CHECK_MSG(is_prime(n) == naive_is_prime(n), to_string(n));
    }
    // Known primes and hard composites.
    for (ull p : {1000000007ULL, 998244353ULL, (1ULL << 61) - 1, 1000000000000000003ULL,
                  18446744073709551557ULL, 4294967291ULL, 999999999989ULL}) {
        CHECK_MSG(is_prime(p), to_string(p));
    }
    for (ull c : {561ULL, 1105ULL, 3215031751ULL, 3825123056546413051ULL,
                  4294967291ULL * 4294967279ULL, 1000000007ULL * 998244353ULL, 18446744073709551615ULL,
                  2152302898747ULL, 3474749660383ULL, 341550071728321ULL}) {
        CHECK_MSG(!is_prime(c), to_string(c));
    }
    // Products of two random primes near 2^32.
    vector<ull> big;
    for (ull x = (1ULL << 32) - 1; big.size() < 50; x--) {
        if (naive_is_prime(x)) big.push_back(x);
    }
    for (int i = 0; i < 300; i++) {
        ull p = big[test::rand_int(0, 49)], q = big[test::rand_int(0, 49)];
        CHECK_MSG(!is_prime(p * q), to_string(p * q));
    }
    test::pass();
}
