/**
 * Title: Number Theoretic Transform (NTT) and Convolution
 * Description: Convolution modulo an NTT-friendly prime p (p - 1 divisible by a large power
 *   of two, e.g. 998244353 = 119 * 2^23 + 1). Templated on the modint type; the primitive
 *   root is found automatically.
 * Usage:
 *   using mint = Mint<998244353>;
 *   vector<mint> c = convolution(a, b);   // c[k] = sum_{i+j=k} a[i] b[j]; size |a|+|b|-1
 *   ntt(v, false);  ntt(v, true);         // in-place transform / inverse (scaled by 1/n);
 *                                         // v.size() must be a power of two dividing p - 1
 * Complexity: O((n + m) log(n + m)); a naive O(nm) loop when min(n, m) <= 32.
 * Notes: Other NTT primes: 167772161 (2^25), 469762049 (2^26), 754974721 (2^24).
 *   For an arbitrary modulus (1e9 + 7) use poly/convolution-any-mod.h.
 */
#pragma once
#include <cassert>

// Smallest primitive root of the prime mint::mod(), cached until the modulus changes.
template <class mint>
mint ntt_primitive_root() {
    static unsigned long long cached_mod = 0;
    static mint g;
    unsigned long long p = mint::mod();
    if (cached_mod != p) {
        vector<unsigned long long> qs;  // prime factors of p - 1
        unsigned long long m = p - 1;
        for (unsigned long long q = 2; q * q <= m; q++) {
            if (m % q == 0) qs.push_back(q);
            while (m % q == 0) m /= q;
        }
        if (m > 1) qs.push_back(m);
        for (unsigned long long c = 2;; c++) {
            bool ok = true;
            for (auto q : qs) ok = ok && mint(c).pow((long long)((p - 1) / q)) != mint(1);
            if (ok) {
                g = mint(c);
                break;
            }
        }
        cached_mod = p;
    }
    return g;
}

template <class mint>
void ntt(vector<mint>& a, bool inverse) {
    int n = (int)a.size();
    if (n <= 1) return;
    unsigned long long p = mint::mod();
    assert((n & (n - 1)) == 0 && (p - 1) % n == 0);
    // Bit-reversal permutation, then iterative butterflies on blocks of size 2 * len.
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    mint g = ntt_primitive_root<mint>();
    if (inverse) g = g.inv();
    vector<mint> w(n / 2);
    for (int len = 1; len < n; len <<= 1) {
        mint step = g.pow((long long)((p - 1) / (2 * len)));  // primitive (2 len)-th root
        w[0] = 1;
        for (int j = 1; j < len; j++) w[j] = w[j - 1] * step;
        for (int i = 0; i < n; i += 2 * len) {
            for (int j = 0; j < len; j++) {
                mint u = a[i + j], v = a[i + j + len] * w[j];
                a[i + j] = u + v;
                a[i + j + len] = u - v;
            }
        }
    }
    if (inverse) {
        mint inv_n = mint(n).inv();
        for (auto& x : a) x *= inv_n;
    }
}

template <class mint>
vector<mint> convolution(vector<mint> a, vector<mint> b) {
    int n = (int)a.size(), m = (int)b.size();
    if (n == 0 || m == 0) return {};
    vector<mint> c(n + m - 1);
    if (min(n, m) <= 32) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) c[i + j] += a[i] * b[j];
        }
        return c;
    }
    int size = 1;
    while (size < n + m - 1) size <<= 1;
    a.resize(size), b.resize(size);
    ntt(a, false), ntt(b, false);
    for (int i = 0; i < size; i++) a[i] *= b[i];
    ntt(a, true);
    copy(a.begin(), a.begin() + (n + m - 1), c.begin());
    return c;
}
