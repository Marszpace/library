/**
 * Title: Big Integer
 * Description: Signed arbitrary-precision integer stored as base-1e9 limbs (little endian)
 *   and a sign. Multiplication is schoolbook for short operands. Otherwise it convolves
 *   the limbs under three NTT primes and rebuilds each exact coefficient by CRT
 *   (ntt_crt) before carrying. Division and remainder are by a machine-size integer only,
 *   truncating toward zero like C++ (the remainder takes the dividend's sign).
 * Usage:
 *   BigInt a("-123456789012345678901234567890"), b = 42;   // from a string or long long
 *   a + b;  a - b;  a * b;  -a;  a.abs();  a += b;  ...
 *   a / 7;  a % 7;                           // divisor: 0 < |d| < 2^32; % returns long long
 *   a < b;  a == b;                          // all comparisons (operator<=>)
 *   cin >> a;  cout << a;  a.to_string();
 * Complexity: +, -, compare O(n); * O(n m) when min(n, m) <= 32 limbs, else
 *   O((n + m) log(n + m)); division by small O(n). n = number of limbs = digits / 9.
 * Notes: Products are exact up to ~7e8 decimal digits (min(n, m) * 1e18 < 2^86).
 */
#pragma once
#include "poly/convolution-any-mod.h"
#include <cassert>

struct BigInt {
    static constexpr unsigned BASE = 1000000000;
    static constexpr int WIDTH = 9;  // decimal digits per limb
    bool neg = false;
    vector<unsigned> limbs;  // no leading zero limbs; zero is {} and never negative

    BigInt(long long v = 0) {
        neg = v < 0;
        unsigned long long u = neg ? 0 - (unsigned long long)v : (unsigned long long)v;
        for (; u > 0; u /= BASE) limbs.push_back(unsigned(u % BASE));
    }
    explicit BigInt(const string& s) {
        int start = 0;
        if (!s.empty() && (s[0] == '-' || s[0] == '+')) neg = s[0] == '-', start = 1;
        for (int end = (int)s.size(); end > start; end -= WIDTH) {
            unsigned x = 0;
            for (int k = max(start, end - WIDTH); k < end; k++) x = x * 10 + unsigned(s[k] - '0');
            limbs.push_back(x);
        }
        trim();
    }

    void trim() {
        while (!limbs.empty() && limbs.back() == 0) limbs.pop_back();
        if (limbs.empty()) neg = false;
    }
    bool is_zero() const { return limbs.empty(); }
    BigInt abs() const {
        BigInt r = *this;
        r.neg = false;
        return r;
    }

    string to_string() const {
        if (limbs.empty()) return "0";
        string s = neg ? "-" : "";
        s += std::to_string(limbs.back());
        for (int i = (int)limbs.size() - 2; i >= 0; i--) {
            string part = std::to_string(limbs[i]);
            s += string(WIDTH - part.size(), '0') + part;
        }
        return s;
    }
    friend ostream& operator<<(ostream& os, const BigInt& x) { return os << x.to_string(); }
    friend istream& operator>>(istream& is, BigInt& x) {
        string s;
        is >> s;
        x = BigInt(s);
        return is;
    }

    // magnitudes
    static int cmp_abs(const vector<unsigned>& a, const vector<unsigned>& b) {
        if (a.size() != b.size()) return a.size() < b.size() ? -1 : 1;
        for (int i = (int)a.size() - 1; i >= 0; i--)
            if (a[i] != b[i]) return a[i] < b[i] ? -1 : 1;
        return 0;
    }
    static vector<unsigned> add_abs(const vector<unsigned>& a, const vector<unsigned>& b) {
        vector<unsigned> r(max(a.size(), b.size()) + 1);
        unsigned carry = 0;
        for (size_t i = 0; i < r.size(); i++) {
            unsigned cur = carry + (i < a.size() ? a[i] : 0) + (i < b.size() ? b[i] : 0);  // < 2^32
            carry = cur >= BASE;
            r[i] = cur - (carry ? BASE : 0);
        }
        return r;
    }
    static vector<unsigned> sub_abs(const vector<unsigned>& a, const vector<unsigned>& b) {  // |a| >= |b|
        vector<unsigned> r(a.size());
        int borrow = 0;
        for (size_t i = 0; i < a.size(); i++) {
            long long cur = (long long)a[i] - borrow - (i < b.size() ? b[i] : 0);
            borrow = cur < 0;
            r[i] = unsigned(cur + (borrow ? BASE : 0));
        }
        return r;
    }
    static vector<unsigned> mul_abs(const vector<unsigned>& a, const vector<unsigned>& b) {
        size_t n = a.size(), m = b.size();
        if (n == 0 || m == 0) return {};
        vector<unsigned> r(n + m);
        if (min(n, m) <= 32) {
            for (size_t i = 0; i < n; i++) {
                unsigned long long carry = 0;
                for (size_t j = 0; j < m; j++) {
                    unsigned long long cur = r[i + j] + (unsigned long long)a[i] * b[j] + carry;  // < BASE^2
                    r[i + j] = unsigned(cur % BASE);
                    carry = cur / BASE;
                }
                r[i + m] = unsigned(carry);
            }
            return r;
        }
        auto conv = [&]<unsigned P>() {
            vector<Mint<P>> x(a.begin(), a.end()), y(b.begin(), b.end());
            return convolution(x, y);
        };
        auto c0 = conv.template operator()<NTT_P0>();
        auto c1 = conv.template operator()<NTT_P1>();
        auto c2 = conv.template operator()<NTT_P2>();
        u128 carry = 0;
        for (size_t k = 0; k < n + m; k++) {
            if (k + 1 < n + m) carry += ntt_crt(c0[k].val(), c1[k].val(), c2[k].val());
            r[k] = unsigned(carry % BASE);
            carry /= BASE;
        }
        return r;
    }

    friend strong_ordering operator<=>(const BigInt& a, const BigInt& b) {
        if (a.neg != b.neg) return a.neg ? strong_ordering::less : strong_ordering::greater;
        int c = cmp_abs(a.limbs, b.limbs);
        return (a.neg ? -c : c) <=> 0;
    }
    friend bool operator==(const BigInt& a, const BigInt& b) = default;

    BigInt operator-() const {
        BigInt r = *this;
        if (!r.is_zero()) r.neg = !r.neg;
        return r;
    }
    friend BigInt operator+(const BigInt& a, const BigInt& b) {
        BigInt r;
        if (a.neg == b.neg) r.limbs = add_abs(a.limbs, b.limbs), r.neg = a.neg;
        else if (cmp_abs(a.limbs, b.limbs) >= 0) r.limbs = sub_abs(a.limbs, b.limbs), r.neg = a.neg;
        else r.limbs = sub_abs(b.limbs, a.limbs), r.neg = b.neg;
        r.trim();
        return r;
    }
    friend BigInt operator-(const BigInt& a, const BigInt& b) { return a + -b; }
    friend BigInt operator*(const BigInt& a, const BigInt& b) {
        BigInt r;
        r.limbs = mul_abs(a.limbs, b.limbs);
        r.neg = a.neg != b.neg;
        r.trim();
        return r;
    }

    // quotient truncated toward zero, and the remainder (sign of *this)
    pair<BigInt, long long> divmod(long long d) const {
        unsigned long long ud = d < 0 ? 0 - (unsigned long long)d : (unsigned long long)d;
        assert(ud != 0 && ud < (1ULL << 32));
        BigInt q;
        q.limbs.resize(limbs.size());
        unsigned long long rem = 0;
        for (int i = (int)limbs.size() - 1; i >= 0; i--) {
            unsigned long long cur = rem * BASE + limbs[i];  // < 2^32 * 1e9 + 1e9 < 2^64
            q.limbs[i] = unsigned(cur / ud);
            rem = cur % ud;
        }
        q.neg = neg != (d < 0);
        q.trim();
        return {q, neg ? -(long long)rem : (long long)rem};
    }
    friend BigInt operator/(const BigInt& a, long long d) { return a.divmod(d).first; }
    friend long long operator%(const BigInt& a, long long d) { return a.divmod(d).second; }

    BigInt& operator+=(const BigInt& o) { return *this = *this + o; }
    BigInt& operator-=(const BigInt& o) { return *this = *this - o; }
    BigInt& operator*=(const BigInt& o) { return *this = *this * o; }
    BigInt& operator/=(long long d) { return *this = *this / d; }
};
