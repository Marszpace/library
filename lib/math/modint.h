/**
 * Title: Modular Integer (compile-time modulus)
 * Description: Integer modulo a constant MOD, 1 <= MOD < 2^31. The value is
 *   always kept reduced in [0, MOD). Division and inv() use extended Euclid,
 *   so MOD need not be prime: the divisor only has to be coprime to MOD.
 * Usage:
 *   using mint = Mint<998244353>;           // or Mint<1000000007>, ...
 *   mint a = 5, b = -3;                     // from any integer type, negatives OK
 *   a + b;  a - b;  a * b;  a / b;  -a;     // also += -= *= /= ++ -- == !=
 *   a.pow(k);  a.inv();  a.val();  mint::mod();
 *   cin >> a;  cout << a;
 * Complexity: + - * O(1); inv() and / O(log MOD); pow(k) O(log k).
 * Notes: inv() asserts gcd(val, MOD) == 1 (so 0 has no inverse unless MOD == 1).
 *   pow(k) needs k >= 0; for a negative k use a.inv().pow(-k).
 */
#pragma once
#include <cassert>

template <unsigned int MOD>
struct Mint {
    static_assert(1 <= MOD && MOD < (1u << 31), "MOD must be in [1, 2^31)");
    using ull = unsigned long long;

    unsigned int v = 0;  // invariant: 0 <= v < MOD

    static constexpr unsigned int mod() { return MOD; }
    constexpr unsigned int val() const { return v; }

    constexpr Mint() = default;

    // Accepts every integer type, including __int128 (even under strict -std=c++20).
    template <class T>
        requires(is_integral_v<T> || is_same_v<T, __int128> || is_same_v<T, unsigned __int128>)
    constexpr Mint(T x) {
        if constexpr (T(-1) < T(0)) {  // signed: reduce in a type wide enough for MOD
            using W = conditional_t<(sizeof(T) > 8), T, long long>;
            W r = W(x) % W(MOD);
            if (r < 0) r += MOD;
            v = (unsigned int)r;
        } else {
            using W = conditional_t<(sizeof(T) > 8), T, ull>;
            v = (unsigned int)(W(x) % W(MOD));
        }
    }

    constexpr Mint& operator+=(const Mint& o) {
        v += o.v;  // < 2^32 since both < 2^31
        if (v >= MOD) v -= MOD;
        return *this;
    }
    constexpr Mint& operator-=(const Mint& o) {
        if (v < o.v) v += MOD;
        v -= o.v;
        return *this;
    }
    constexpr Mint& operator*=(const Mint& o) {
        v = (unsigned int)((ull)v * o.v % MOD);
        return *this;
    }
    constexpr Mint& operator/=(const Mint& o) { return *this *= o.inv(); }

    constexpr Mint operator+() const { return *this; }
    constexpr Mint operator-() const { return Mint() - *this; }
    constexpr Mint& operator++() { return *this += 1; }
    constexpr Mint& operator--() { return *this -= 1; }
    constexpr Mint operator++(int) { Mint old = *this; ++*this; return old; }
    constexpr Mint operator--(int) { Mint old = *this; --*this; return old; }

    friend constexpr Mint operator+(Mint a, const Mint& b) { return a += b; }
    friend constexpr Mint operator-(Mint a, const Mint& b) { return a -= b; }
    friend constexpr Mint operator*(Mint a, const Mint& b) { return a *= b; }
    friend constexpr Mint operator/(Mint a, const Mint& b) { return a /= b; }
    friend constexpr bool operator==(const Mint& a, const Mint& b) { return a.v == b.v; }
    friend constexpr bool operator!=(const Mint& a, const Mint& b) { return a.v != b.v; }

    // this^k by binary exponentiation, k >= 0.
    constexpr Mint pow(long long k) const {
        assert(k >= 0);
        Mint base = *this, res = 1;
        for (; k > 0; k >>= 1) {
            if (k & 1) res *= base;
            base *= base;
        }
        return res;
    }

    // Inverse via extended Euclid on (v, MOD). Invariant: x * v == a (mod MOD).
    constexpr Mint inv() const {
        long long a = v, b = MOD, x = 1, y = 0;
        while (b != 0) {
            long long q = a / b;
            a -= q * b, swap(a, b);
            x -= q * y, swap(x, y);
        }
        assert(a == 1 && "Mint::inv: value is not coprime to MOD");
        return Mint(x);
    }

    friend ostream& operator<<(ostream& os, const Mint& m) { return os << m.v; }
    friend istream& operator>>(istream& is, Mint& m) {
        long long x;
        is >> x;
        m = Mint(x);
        return is;
    }
};
