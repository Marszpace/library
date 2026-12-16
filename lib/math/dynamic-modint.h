/**
 * Title: Modular Integer (runtime modulus, Barrett reduction)
 * Description: Same interface as Mint, but the modulus is set at runtime with set_mod
 *   (1 <= mod < 2^31). Multiplication uses Barrett reduction, avoiding a slow 64-bit
 *   division by a non-constant. The ID template parameter gives independent moduli.
 *   inv() uses extended Euclid: the value only needs to be coprime to the modulus.
 * Usage:
 *   using dmint = DynamicMint<0>;
 *   dmint::set_mod(m);                     // before creating values; default 998244353
 *   dmint a = 5, b = -3;  a * b;  a / b;  a.pow(k);  a.inv();  a.val();  dmint::mod();
 *   cin >> a;  cout << a;
 *   using other = DynamicMint<1>;  other::set_mod(p2);   // a second, independent modulus
 * Complexity: + - * O(1); inv() and / O(log mod); pow(k) O(log k).
 * Notes: Values created before a set_mod call are meaningless afterwards.
 */
#pragma once
#include <cassert>

template <int ID = 0>
struct DynamicMint {
    using ull = unsigned long long;

    static unsigned int& mod_ref() {
        static unsigned int m = 998244353;
        return m;
    }
    static ull& barrett_ref() {  // ceil(2^64 / mod), stored mod 2^64
        static ull im = ull(-1) / 998244353 + 1;
        return im;
    }
    static void set_mod(unsigned int m) {
        assert(1 <= m && m < (1u << 31));
        mod_ref() = m;
        barrett_ref() = ull(-1) / m + 1;
    }
    static unsigned int mod() { return mod_ref(); }

    unsigned int v = 0;  // invariant: 0 <= v < mod()
    unsigned int val() const { return v; }

    DynamicMint() = default;
    template <class T>
        requires(is_integral_v<T> || is_same_v<T, __int128> || is_same_v<T, unsigned __int128>)
    DynamicMint(T x) {
        if constexpr (T(-1) < T(0)) {
            using W = conditional_t<(sizeof(T) > 8), T, long long>;
            W r = W(x) % W(mod());
            if (r < 0) r += mod();
            v = (unsigned int)r;
        } else {
            using W = conditional_t<(sizeof(T) > 8), T, ull>;
            v = (unsigned int)(W(x) % W(mod()));
        }
    }

    // a * b mod m for a, b < m: q estimates floor(z / m) from below by at most 1.
    static unsigned int mul_mod(unsigned int a, unsigned int b) {
        ull z = (ull)a * b;
        ull q = (ull)(((unsigned __int128)z * barrett_ref()) >> 64);
        ull r = q * mod();
        return (unsigned int)(z - r + (z < r ? mod() : 0));
    }

    DynamicMint& operator+=(const DynamicMint& o) {
        v += o.v;
        if (v >= mod()) v -= mod();
        return *this;
    }
    DynamicMint& operator-=(const DynamicMint& o) {
        if (v < o.v) v += mod();
        v -= o.v;
        return *this;
    }
    DynamicMint& operator*=(const DynamicMint& o) {
        v = mul_mod(v, o.v);
        return *this;
    }
    DynamicMint& operator/=(const DynamicMint& o) { return *this *= o.inv(); }

    DynamicMint operator+() const { return *this; }
    DynamicMint operator-() const { return DynamicMint() - *this; }
    DynamicMint& operator++() { return *this += 1; }
    DynamicMint& operator--() { return *this -= 1; }
    DynamicMint operator++(int) { DynamicMint old = *this; ++*this; return old; }
    DynamicMint operator--(int) { DynamicMint old = *this; --*this; return old; }

    friend DynamicMint operator+(DynamicMint a, const DynamicMint& b) { return a += b; }
    friend DynamicMint operator-(DynamicMint a, const DynamicMint& b) { return a -= b; }
    friend DynamicMint operator*(DynamicMint a, const DynamicMint& b) { return a *= b; }
    friend DynamicMint operator/(DynamicMint a, const DynamicMint& b) { return a /= b; }
    friend bool operator==(const DynamicMint& a, const DynamicMint& b) { return a.v == b.v; }
    friend bool operator!=(const DynamicMint& a, const DynamicMint& b) { return a.v != b.v; }

    DynamicMint pow(long long k) const {
        assert(k >= 0);
        DynamicMint base = *this, res = 1;
        for (; k > 0; k >>= 1) {
            if (k & 1) res *= base;
            base *= base;
        }
        return res;
    }
    DynamicMint inv() const {
        long long a = v, b = mod(), x = 1, y = 0;  // invariant: x * v == a (mod m)
        while (b != 0) {
            long long q = a / b;
            a -= q * b, swap(a, b);
            x -= q * y, swap(x, y);
        }
        assert(a == 1 && "DynamicMint::inv: value is not coprime to the modulus");
        return DynamicMint(x);
    }

    friend ostream& operator<<(ostream& os, const DynamicMint& m) { return os << m.v; }
    friend istream& operator>>(istream& is, DynamicMint& m) {
        long long x;
        is >> x;
        m = DynamicMint(x);
        return is;
    }
};
