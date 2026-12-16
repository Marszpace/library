/**
 * Title: Convolution for Any Modulus, and Modulo 2^64
 * Description: Convolves under three NTT primes and recovers the exact coefficients by CRT
 *   (Garner). convolution_any_mod works for any modint with modulus below 2^31;
 *   convolution_u64 computes the result modulo 2^64 by splitting values into 32-bit halves.
 * Usage:
 *   using mint = Mint<1000000007>;
 *   vector<mint> c = convolution_any_mod(a, b);
 *   vector<unsigned long long> d = convolution_u64(x, y);   // wraps mod 2^64
 *   ntt_crt(r0, r1, r2);   // exact x < 2^86 from x mod 998244353, 167772161, 469762049
 * Complexity: convolution_any_mod: 9 NTTs; convolution_u64: 18 NTTs, both of size
 *   about n + m. A naive loop is used when min(n, m) <= 32.
 * Notes: Exactness needs min(n, m) * (mod - 1)^2 < 2^86 (fine for n up to ~2^24), and for
 *   convolution_u64 min(n, m) * 2^65 < 2^86.
 */
#pragma once
#include "math/modint.h"
#include "poly/ntt.h"

using u128 = unsigned __int128;

constexpr unsigned NTT_P0 = 998244353, NTT_P1 = 167772161, NTT_P2 = 469762049;

// The unique x in [0, P0 P1 P2) with x = r_i (mod P_i). Garner: x = t0 + t1 P0 + t2 P0 P1.
u128 ntt_crt(unsigned r0, unsigned r1, unsigned r2) {
    using M1 = Mint<NTT_P1>;
    using M2 = Mint<NTT_P2>;
    static const M1 inv_p0 = M1(NTT_P0).inv();
    static const M2 inv_p0p1 = (M2(NTT_P0) * M2(NTT_P1)).inv();
    unsigned long long t0 = r0;
    unsigned long long t1 = ((M1(r1) - M1(t0)) * inv_p0).val();
    unsigned long long t2 = ((M2(r2) - M2(t0) - M2(t1) * M2(NTT_P0)) * inv_p0p1).val();
    return t0 + (u128)t1 * NTT_P0 + (u128)t2 * NTT_P0 * NTT_P1;
}

template <class mint>
vector<mint> convolution_any_mod(const vector<mint>& a, const vector<mint>& b) {
    int n = (int)a.size(), m = (int)b.size();
    if (n == 0 || m == 0) return {};
    if (min(n, m) <= 32) {
        vector<mint> c(n + m - 1);
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) c[i + j] += a[i] * b[j];
        }
        return c;
    }
    auto conv_mod = [&]<unsigned P>() {
        vector<Mint<P>> x(n), y(m);
        for (int i = 0; i < n; i++) x[i] = a[i].val();
        for (int i = 0; i < m; i++) y[i] = b[i].val();
        return convolution(x, y);
    };
    auto c0 = conv_mod.template operator()<NTT_P0>();
    auto c1 = conv_mod.template operator()<NTT_P1>();
    auto c2 = conv_mod.template operator()<NTT_P2>();
    vector<mint> c(n + m - 1);
    for (int i = 0; i < n + m - 1; i++) c[i] = mint(ntt_crt(c0[i].val(), c1[i].val(), c2[i].val()));
    return c;
}

vector<unsigned long long> convolution_u64(const vector<unsigned long long>& a,
                                           const vector<unsigned long long>& b) {
    int n = (int)a.size(), m = (int)b.size();
    if (n == 0 || m == 0) return {};
    vector<unsigned long long> c(n + m - 1);
    if (min(n, m) <= 32) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) c[i + j] += a[i] * b[j];
        }
        return c;
    }
    int size = 1;
    while (size < n + m - 1) size <<= 1;
    // With a = a1 2^32 + a0: a b = a0 b0 + 2^32 (a0 b1 + a1 b0)  (mod 2^64).
    // lo = conv(a0, b0) and mid = conv(a0, b1) + conv(a1, b0) are exact below 2^86.
    auto halves = [&]<unsigned P>() {
        auto split = [&](const vector<unsigned long long>& v, int shift) {
            vector<Mint<P>> r(size);
            for (size_t i = 0; i < v.size(); i++) r[i] = (unsigned)(v[i] >> shift);
            ntt(r, false);
            return r;
        };
        auto a0 = split(a, 0), a1 = split(a, 32), b0 = split(b, 0), b1 = split(b, 32);
        for (int i = 0; i < size; i++) {
            a1[i] = a0[i] * b1[i] + a1[i] * b0[i];
            a0[i] *= b0[i];
        }
        ntt(a0, true), ntt(a1, true);
        return pair{a0, a1};
    };
    auto [lo0, mid0] = halves.template operator()<NTT_P0>();
    auto [lo1, mid1] = halves.template operator()<NTT_P1>();
    auto [lo2, mid2] = halves.template operator()<NTT_P2>();
    for (int i = 0; i < n + m - 1; i++) {
        u128 lo = ntt_crt(lo0[i].val(), lo1[i].val(), lo2[i].val());
        u128 mid = ntt_crt(mid0[i].val(), mid1[i].val(), mid2[i].val());
        c[i] = (unsigned long long)lo + ((unsigned long long)mid << 32);
    }
    return c;
}
