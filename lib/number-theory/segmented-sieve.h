/**
 * Title: Segmented Sieve
 * Description: Sieve of Eratosthenes over odd numbers only, processed in cache-sized blocks.
 *   primes_up_to(n) lists all primes <= n (n up to about 1e9 in well under a second per 1e8);
 *   primes_in_range(lo, hi) lists primes in [lo, hi) for large lo and a moderate hi - lo.
 * Usage:
 *   vector<int> ps = primes_up_to(1000000000);          // 50847534 primes
 *   vector<long long> qs = primes_in_range(1e12, 1e12 + 1e6);
 * Complexity: primes_up_to O(n log log n) time, O(sqrt n + block) memory plus the output.
 *   primes_in_range O((hi - lo) log log hi + sqrt hi) time, O(hi - lo + sqrt hi) memory.
 * Notes: Needs smallest prime factors, phi or mu? Use number-theory/sieve.h.
 */
#pragma once

vector<int> primes_up_to(int n) {
    if (n < 2) return {};
    int r = (int)sqrt((double)n);
    while ((long long)r * r > n) r--;
    while ((long long)(r + 1) * (r + 1) <= n) r++;
    // Odd primes p <= sqrt(n), each with its next odd multiple to cross off, stored as
    // an index k for the number 2k + 1 (starting at p * p).
    vector<pair<int, int>> base;
    vector<char> small(r + 1, true);
    for (int p = 3; p <= r; p += 2) {
        if (!small[p]) continue;
        base.push_back({p, p * p / 2});
        for (int j = p * p; j <= r; j += 2 * p) small[j] = false;
    }
    vector<int> primes = {2};
    const int B = 1 << 16;
    vector<char> alive(B);
    int last = (n - 1) / 2;  // odd numbers 3..n are indices 1..last
    for (int lo = 1; lo <= last; lo += B) {
        int hi = min(last + 1, lo + B);
        fill(alive.begin(), alive.begin() + (hi - lo), true);
        for (auto& [p, k] : base) {
            for (; k < hi; k += p) alive[k - lo] = false;  // the step 2p in numbers is p in k
        }
        for (int k = lo; k < hi; k++) {
            if (alive[k - lo]) primes.push_back(2 * k + 1);
        }
    }
    return primes;
}

vector<long long> primes_in_range(long long lo, long long hi) {
    lo = max(lo, 2LL);
    if (lo >= hi) return {};
    long long r = (long long)sqrtl((long double)(hi - 1));
    while (r * r > hi - 1) r--;
    while ((r + 1) * (r + 1) <= hi - 1) r++;
    vector<char> alive(hi - lo, true);
    for (long long p : primes_up_to((int)r)) {
        for (long long m = max(p * p, (lo + p - 1) / p * p); m < hi; m += p) alive[m - lo] = false;
    }
    vector<long long> res;
    for (long long x = lo; x < hi; x++) {
        if (alive[x - lo]) res.push_back(x);
    }
    return res;
}
