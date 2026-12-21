/**
 * Title: Montgomery Modular Integer (32 / 64 bit, odd runtime modulus)
 * Description: Modint for any odd modulus set at runtime, up to 2^32 - 1 (32-bit) or
 *   2^64 - 1 (64-bit). Values are stored as x R mod m (R = 2^32 or 2^64), so a product
 *   needs one wide multiply and a REDC step, no division. The 64-bit version is the fast
 *   choice for Miller-Rabin and Pollard rho on 64-bit numbers.
 * Usage:
 *   using mm = MontMint64<>;                 // or MontMint32<>; MontMint64<1> = another modulus
 *   mm::set_mod(m);                          // m odd
 *   mm a = 5, b = 7;
 *   a + b;  a - b;  a * b;  a / b;  -a;  a == b;   // also += -= *= /=
 *   a.pow(e);  a.inv();  a.val();  mm::mod();
 * Complexity: + - * O(1); pow O(log e); inv O(log m).
 * Notes: Set the modulus before creating values. inv() uses extended Euclid, so the value
 *   only has to be coprime to m. For an even modulus use dynamic-modint or mod-mul-64.
 */
#pragma once
#include <cassert>

template <class U, class W, int ID>
struct MontgomeryMint {
    static constexpr int BITS = 8 * sizeof(U);
    static inline U m = 1, m_inv = 1, r2 = 0;  // m * m_inv == 1 (mod 2^BITS), r2 = R^2 mod m

    static void set_mod(U mod) {
        assert(mod % 2 == 1);
        m = mod, m_inv = mod;
        for (int i = 0; i < 6; i++) m_inv *= U(2) - mod * m_inv;  // Newton: doubles correct bits
        W r = (W(1) << BITS) % mod;  // R mod m (W is twice as wide as U)
        r2 = U(r * r % mod);
    }
    static U mod() { return m; }

    // t < m R  ->  t / R mod m. The low halves of t and q m agree, so their difference is
    // an exact multiple of R and the high halves give the quotient.
    static U reduce(W t) {
        U q = U(t) * m_inv;
        U hi = U(t >> BITS), sub = U((W(q) * m) >> BITS);
        return hi >= sub ? hi - sub : hi + (m - sub);
    }

    U v = 0;  // x R mod m

    MontgomeryMint() = default;
    template <class T>
        requires(is_integral_v<T> || is_same_v<T, __int128> || is_same_v<T, unsigned __int128>)
    MontgomeryMint(T x) {
        using UL = conditional_t<(sizeof(T) > 8), unsigned __int128, unsigned long long>;
        bool neg = false;
        UL ax = UL(x);
        if constexpr (T(-1) < T(0)) {
            neg = x < 0;
            if (neg) ax = UL(0) - ax;  // |x|, also for the minimum value
        }
        U r = U(ax % m);
        if (neg && r) r = m - r;
        v = reduce(W(r) * r2);
    }

    U val() const { return reduce(v); }

    MontgomeryMint& operator+=(const MontgomeryMint& o) {
        U s = v + o.v;
        if (s < v || s >= m) s -= m;  // s < v: wrapped past 2^BITS
        v = s;
        return *this;
    }
    MontgomeryMint& operator-=(const MontgomeryMint& o) {
        v = v >= o.v ? v - o.v : v + (m - o.v);
        return *this;
    }
    MontgomeryMint& operator*=(const MontgomeryMint& o) {
        v = reduce(W(v) * o.v);
        return *this;
    }
    MontgomeryMint& operator/=(const MontgomeryMint& o) { return *this *= o.inv(); }

    MontgomeryMint operator-() const { return MontgomeryMint() - *this; }
    friend MontgomeryMint operator+(MontgomeryMint a, const MontgomeryMint& b) { return a += b; }
    friend MontgomeryMint operator-(MontgomeryMint a, const MontgomeryMint& b) { return a -= b; }
    friend MontgomeryMint operator*(MontgomeryMint a, const MontgomeryMint& b) { return a *= b; }
    friend MontgomeryMint operator/(MontgomeryMint a, const MontgomeryMint& b) { return a /= b; }
    friend bool operator==(const MontgomeryMint& a, const MontgomeryMint& b) { return a.v == b.v; }

    MontgomeryMint pow(unsigned long long e) const {
        MontgomeryMint base = *this, res = 1;
        for (; e; e >>= 1) {
            if (e & 1) res *= base;
            base *= base;
        }
        return res;
    }

    MontgomeryMint inv() const {
        // extended Euclid on (val, m) with signed 128-bit coefficients
        using S = __int128;
        S a = val(), b = m, x = 1, y = 0;
        while (b != 0) {
            S q = a / b;
            a -= q * b, swap(a, b);
            x -= q * y, swap(x, y);
        }
        assert(a == 1 && "MontgomeryMint::inv: value is not coprime to the modulus");
        if (x < 0) x += m;
        return MontgomeryMint((unsigned long long)x);
    }

    friend ostream& operator<<(ostream& os, const MontgomeryMint& a) { return os << a.val(); }
};

template <int ID = 0>
using MontMint32 = MontgomeryMint<uint32_t, uint64_t, ID>;
template <int ID = 0>
using MontMint64 = MontgomeryMint<uint64_t, unsigned __int128, ID>;
