/**
 * Title: Combinatorics (factorials and binomials mod p)
 * Description: Factorials, inverse factorials and inverses of 1..n modulo a prime p,
 *   growing on demand. Templated on the modint type (Mint<p> or DynamicMint).
 * Usage:
 *   Combinatorics<mint> comb;             // optional: comb(n) to precompute up to n
 *   comb.fact(n);  comb.inv_fact(n);  comb.inv(n);         // n >= 1 for inv
 *   comb.binom(n, k);                     // C(n, k); 0 if k < 0 or k > n
 *   comb.perm(n, k);                      // n! / (n - k)!; 0 if k < 0 or k > n
 *   comb.multichoose(n, k);               // C(n + k - 1, k): multisets of size k from n kinds
 *   comb.multinomial({a, b, c});          // (a + b + c)! / (a! b! c!)
 *   comb.catalan(n);                      // C(2n, n) / (n + 1)
 * Complexity: O(1) per query after O(n) growth (amortized doubling).
 * Notes: Requires every argument of fact/inv_fact/inv to be < p (p prime), so the tables
 *   never contain 0 divisors. For n >= p use number-theory/lucas.h.
 */
#pragma once
#include <cassert>

template <class mint>
struct Combinatorics {
    vector<mint> f, fi, iv;  // f[i] = i!, fi[i] = 1 / i!, iv[i] = 1 / i (iv[0] unused)

    Combinatorics(int n = 0) : f(1, mint(1)), fi(1, mint(1)), iv(1, mint(0)) { ensure(n); }

    void ensure(int n) {
        int old = (int)f.size();
        if (n < old) return;
        assert(n < (long long)mint::mod() && "Combinatorics: arguments must be < p");
        // Grow by doubling, but never to p or beyond: p! = 0 would poison inv_fact.
        int sz = (int)min<long long>(max(n + 1, 2 * old), mint::mod());
        f.resize(sz), fi.resize(sz), iv.resize(sz);
        for (int i = old; i < sz; i++) f[i] = f[i - 1] * mint(i);
        fi[sz - 1] = f[sz - 1].inv();
        for (int i = sz - 1; i > old; i--) fi[i - 1] = fi[i] * mint(i);
        for (int i = max(old, 1); i < sz; i++) iv[i] = fi[i] * f[i - 1];
    }

    mint fact(int n) { return ensure(n), f[n]; }
    mint inv_fact(int n) { return ensure(n), fi[n]; }
    mint inv(int n) {
        assert(n >= 1);
        return ensure(n), iv[n];
    }
    mint binom(int n, int k) {
        if (k < 0 || k > n) return mint(0);
        ensure(n);
        return f[n] * fi[k] * fi[n - k];
    }
    mint perm(int n, int k) {
        if (k < 0 || k > n) return mint(0);
        ensure(n);
        return f[n] * fi[n - k];
    }
    mint multichoose(int n, int k) {
        if (n == 0) return mint(k == 0 ? 1 : 0);
        return binom(n + k - 1, k);
    }
    mint multinomial(const vector<int>& parts) {
        int total = 0;
        for (int x : parts) total += x;
        mint res = fact(total);
        for (int x : parts) res *= fi[x];
        return res;
    }
    mint catalan(int n) { return binom(2 * n, n) * inv(n + 1); }
};
