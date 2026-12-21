/**
 * Title: Fraction (exact rational)
 * Description: Rational number num / den kept normalized: den > 0 and gcd(num, den) = 1
 *   (zero is 0/1). Arithmetic divides by gcds first to delay overflow; comparison
 *   cross-multiplies in 128 bits. Works as the field T of gauss-mod and
 *   characteristic-polynomial.
 * Usage:
 *   Fraction<long long> a(3, 6), b = 2;     // 1/2 and 2/1
 *   a + b;  a - b;  a * b;  a / b;  -a;     // also += -= *= /=
 *   a < b;  a == b;  (a <=> b);
 *   a.num;  a.den;  a.floor();  a.ceil();  (double)a;
 * Complexity: O(log) per operation (gcd).
 * Notes: Results must still fit in T (long long); intermediate products are reduced by
 *   gcds, not widened. Use T = __int128 for more room (comparison then needs |values|
 *   below 2^63 to stay exact).
 */
#pragma once
#include <cassert>

template <class T = long long>
struct Fraction {
    using Wide = conditional_t<(sizeof(T) <= 8), __int128, T>;
    T num = 0, den = 1;

    static T gcd_abs(T a, T b) {
        if (a < 0) a = -a;
        if (b < 0) b = -b;
        while (b) a %= b, swap(a, b);
        return a;
    }

    Fraction(T n = 0, T d = 1) : num(n), den(d) {
        assert(den != 0);
        if (den < 0) num = -num, den = -den;
        T g = gcd_abs(num, den);
        if (g > 1) num /= g, den /= g;
    }

    Fraction operator-() const { return Fraction(-num, den); }
    friend Fraction operator+(const Fraction& a, const Fraction& b) {
        T g = gcd_abs(a.den, b.den);
        return Fraction(a.num * (b.den / g) + b.num * (a.den / g), a.den / g * b.den);
    }
    friend Fraction operator-(const Fraction& a, const Fraction& b) { return a + (-b); }
    friend Fraction operator*(const Fraction& a, const Fraction& b) {
        T g1 = gcd_abs(a.num, b.den), g2 = gcd_abs(b.num, a.den);  // >= 1: dens are nonzero
        return Fraction((a.num / g1) * (b.num / g2), (a.den / g2) * (b.den / g1));
    }
    friend Fraction operator/(const Fraction& a, const Fraction& b) {
        assert(b.num != 0);
        return a * Fraction(b.den, b.num);
    }
    Fraction& operator+=(const Fraction& o) { return *this = *this + o; }
    Fraction& operator-=(const Fraction& o) { return *this = *this - o; }
    Fraction& operator*=(const Fraction& o) { return *this = *this * o; }
    Fraction& operator/=(const Fraction& o) { return *this = *this / o; }

    friend bool operator==(const Fraction& a, const Fraction& b) { return a.num == b.num && a.den == b.den; }
    friend strong_ordering operator<=>(const Fraction& a, const Fraction& b) {
        return Wide(a.num) * b.den <=> Wide(b.num) * a.den;
    }

    T floor() const { return num >= 0 ? num / den : -((-num + den - 1) / den); }
    T ceil() const { return num >= 0 ? (num + den - 1) / den : -(-num / den); }
    explicit operator double() const { return (double)num / (double)den; }
    friend ostream& operator<<(ostream& os, const Fraction& f) { return os << f.num << '/' << f.den; }
};
