/**
 * Title: Du's Sieve (Prefix Sums via a Dirichlet Partner)
 * Description: Prefix sums S_f(v) of an arithmetic function f at every v in Q_n, when some g
 *   and h = f * g (Dirichlet product) have easy prefix sums:
 *   g(1) S_f(v) = S_h(v) - sum_{d=2}^{v} g(d) S_f(v / d), grouped by equal v / d.
 *   Values below small.size() come from a sieve; with that ~n^(2/3) the cost is O(n^(2/3)).
 *   totient_prefix (phi * 1 = id) and mobius_prefix (mu * 1 = e) are ready-made.
 * Usage:
 *   // small[v] = S_f(v) for 0 <= v < L (small[0] = 0); sum_g(v), sum_h(v) for any v >= 0
 *   QuotientTable<T> s = du_sieve<T>(n, small, sum_g, sum_h);   // s[v] for v in Q_n
 *   auto phi = totient_prefix<mint>(n);  phi[n];   // sum_{i <= n} phi(i)
 *   auto mu = mobius_prefix<long long>(n);  mu[n]; // Mertens function
 * Complexity: O(n / sqrt(L) + L) time (O(n^(2/3)) for L = n^(2/3)), O(sqrt n + L) memory.
 *   The ready-made ones sieve up to min(n^(2/3), 1e7): n = 1e10 in ~0.3 s.
 * Notes: g(1) must be invertible in T (T(1) / g(1); g(1) = 1 works for integers).
 */
#pragma once
#include "number-theory/quotient-table.h"
#include "number-theory/sieve.h"

template <class T, class SG, class SH>
QuotientTable<T> du_sieve(long long n, const vector<T>& small, SG sum_g, SH sum_h) {
    QuotientTable<T> s(n);
    T inv_g1 = T(1) / (sum_g(1) - sum_g(0));
    for (long long v : s.keys()) {  // ascending, so every s[v / d] with d >= 2 is ready
        if (v < (long long)small.size()) {
            s[v] = small[v];
            continue;
        }
        T acc = sum_h(v);
        for (long long l = 2, r; l <= v; l = r + 1) {
            long long q = v / l;
            r = v / q;  // v / d == q exactly for d in [l, r]; q is in Q_n
            acc -= (sum_g(r) - sum_g(l - 1)) * s[q];
        }
        s[v] = acc * inv_g1;
    }
    return s;
}

// Sieve bound for the ready-made prefix sums: about n^(2/3), capped for memory.
inline long long du_sieve_bound(long long n) {
    long long l = (long long)cbrtl((long double)n);
    return min({n, l * l, (long long)1e7}) + 1;
}

template <class T>
QuotientTable<T> totient_prefix(long long n) {
    LinearSieve sv((int)du_sieve_bound(n));
    auto phi = sv.phi();
    vector<T> small(phi.size(), T(0));
    for (size_t i = 1; i < phi.size(); i++) small[i] = small[i - 1] + T(phi[i]);
    return du_sieve<T>(
        n, small, [](long long v) { return T(v); },
        [](long long v) { return T((__int128)v * (v + 1) / 2); });  // phi * 1 = id
}

template <class T>
QuotientTable<T> mobius_prefix(long long n) {
    LinearSieve sv((int)du_sieve_bound(n));
    auto mu = sv.mu();
    vector<T> small(mu.size(), T(0));
    for (size_t i = 1; i < mu.size(); i++) small[i] = small[i - 1] + T(mu[i]);
    return du_sieve<T>(
        n, small, [](long long v) { return T(v); },
        [](long long v) { return T(v >= 1 ? 1 : 0); });  // mu * 1 = e
}
