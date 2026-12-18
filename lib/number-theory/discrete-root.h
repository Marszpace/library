/**
 * Title: Discrete k-th Root modulo a Prime
 * Description: Solves x^k = a (mod p). a is split into its parts in the Sylow subgroups
 *   of the cyclic group mod p. For a prime q of p - 1 not dividing k the q-part's root is a
 *   power; otherwise its discrete log in the subgroup of order q^s (Pohlig-Hellman: base-q
 *   digits, each by BSGS in the subgroup of order q) is divided by k. All roots are x times
 *   the gcd(k, p - 1) roots of unity. discrete_log_primitive uses the same digit logs.
 * Usage:
 *   long long x = kth_root_mod(k, a, p);      // any root, or -1 (0^0 = 1: k = 0 needs a = 1)
 *   vector<ull> xs = kth_roots_mod(k, a, p);   // all roots, sorted (can be up to p - 1 many)
 *   ull t = discrete_log_primitive(r, a, p);   // a = r^t, r a primitive root, a != 0
 *   ull L = sylow_log(gamma, h, q, s, p);      // gamma of order q^s, h a power of gamma
 * Complexity: factoring p - 1 plus O(log^2 p) per prime of p - 1, plus O(s (sqrt q + log p)
 *   log p) for each q^s || p - 1 that needs a log (q | k for kth_root_mod).
 * Notes: p prime, up to ~1e18 (the BSGS needs sqrt of the largest prime factor of p - 1).
 */
#pragma once
#include "number-theory/primitive-root.h"
#include "number-theory/extended-gcd.h"

// L in [0, q^s) with gamma^L = h, where gamma has order q^s (q prime) and h is a power of it.
// Pohlig-Hellman digits: each base-q digit is a BSGS log in the subgroup of order q.
inline ull sylow_log(ull gamma, ull h, ull q, int s, ull p) {
    ull qs = 1;
    for (int i = 0; i < s; i++) qs *= q;
    ull g1 = mod_pow(gamma, qs / q, p), m = (ull)sqrtl((long double)q) + 1;  // g1: order q
    vector<pair<ull, ull>> baby(m);
    ull cur = 1;
    for (ull j = 0; j < m; j++) baby[j] = {cur, j}, cur = mod_mul(cur, g1, p);
    sort(baby.begin(), baby.end());
    ull giant = mod_pow(g1, (q - m % q) % q, p);  // g1^(-m)
    auto log_g1 = [&](ull v) {
        for (ull i = 0;; i++, v = mod_mul(v, giant, p)) {
            auto it = lower_bound(baby.begin(), baby.end(), pair<ull, ull>{v, 0});
            if (it != baby.end() && it->first == v) return i * m + it->second;
        }
    };
    ull gamma_inv = mod_pow(gamma, qs - 1, p), L = 0, qi = 1;
    for (int i = 0; i < s; i++, qi *= q) {
        ull v = mod_pow(mod_mul(h, mod_pow(gamma_inv, L, p), p), qs / (qi * q), p);
        L += log_g1(v) * qi;
    }
    return L;
}

inline ull discrete_log_primitive(ull r, ull y, ull p) {
    ull n = p - 1, result = 0, modulus = 1;
    for (auto [q, s] : prime_factor_counts(n)) {
        ull qs = 1;
        for (int i = 0; i < s; i++) qs *= q;
        ull t = sylow_log(mod_pow(r, n / qs, p), mod_pow(y, n / qs, p), q, s, p);  // log mod q^s
        ull diff = (t + qs - result % qs) % qs;  // CRT with result mod modulus
        ull inv = (ull)mod_inverse((long long)(modulus % qs), (long long)qs);
        result += modulus * mod_mul(diff, inv, qs), modulus *= qs;
    }
    return result;
}

inline long long kth_root_mod(ull k, ull a, ull p) {
    a %= p;
    if (k == 0) return a == 1 ? 1 : -1;
    if (a == 0) return 0;
    ull n = p - 1;
    if (mod_pow(a, n / gcd(k, n), p) != 1) return -1;  // not a k-th power
    // Solve inside each Sylow subgroup: a = prod a_q with a_q = a^(e_q), e_q = 1 mod q^s and
    // 0 mod the other prime powers. A log is needed only for primes q dividing k.
    ull x = 1 % p, r = 0;
    for (auto [q, s] : prime_factor_counts(n)) {
        ull qs = 1;
        for (int i = 0; i < s; i++) qs *= q;
        ull rest = n / qs;
        ull e = mod_mul(rest, (ull)mod_inverse((long long)(rest % qs), (long long)qs), n);
        ull aq = mod_pow(a, e, p), d = gcd(k, qs), xq;
        if (d == 1) {
            xq = mod_pow(aq, (ull)mod_inverse((long long)(k % qs), (long long)qs), p);
        } else {
            if (!r) r = (ull)primitive_root(p);
            ull gamma = mod_pow(r, rest, p);  // generates the subgroup of order q^s
            ull L = sylow_log(gamma, aq, q, s, p), m = qs / d;  // k y = L (mod q^s), d | L
            ull y = m == 1 ? 0 : mod_mul(L / d % m, (ull)mod_inverse((long long)(k / d % m), (long long)m), m);
            xq = mod_pow(gamma, y, p);
        }
        x = mod_mul(x, xq, p);
    }
    return (long long)x;
}

inline vector<ull> kth_roots_mod(ull k, ull a, ull p) {
    a %= p;
    if (k == 0) {
        if (a != 1) return {};
        vector<ull> all(p);
        iota(all.begin(), all.end(), 0ULL);
        return all;
    }
    if (a == 0) return {0};
    long long x = kth_root_mod(k, a, p);
    if (x < 0) return {};
    ull g = gcd(k, p - 1), zeta = mod_pow((ull)primitive_root(p), (p - 1) / g, p);
    vector<ull> roots(g);
    ull cur = (ull)x;
    for (ull i = 0; i < g; i++) roots[i] = cur, cur = mod_mul(cur, zeta, p);
    sort(roots.begin(), roots.end());
    return roots;
}
