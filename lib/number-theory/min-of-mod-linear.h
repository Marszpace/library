/**
 * Title: Minimum of a Linear Function mod m, First Hit of a Range
 * Description: mod_linear_min(n, m, a, b) = min over 0 <= x < n of (a x + b) mod m.
 *   mod_linear_first(m, a, b, l, r) = the smallest x >= 0 with l <= (a x + b) mod m < r,
 *   or -1. Both recurse on a modulus at most half the previous one (or, for _first, a
 *   Euclid step), so they are logarithmic.
 * Usage:
 *   long long v = mod_linear_min(n, m, a, b);          // n >= 1, m >= 1, any a, b
 *   long long x = mod_linear_first(m, a, b, l, r);      // -1 if no x
 *   long long arg = mod_linear_first(m, a, b, v, v + 1); // smallest argmin (it is < n)
 * Complexity: O(log m) each.
 * Notes: m up to ~4e18 (products go through __int128).
 */
#pragma once
#include <cassert>

// 0 <= a, b < m. As x grows, either the values climb by a and wrap (2a <= m: the minimum is
// b or a value right after a wrap, and those form a progression mod a), or they fall by
// c = m - a (the minimum is the last value or one just before a wrap, a progression mod c).
long long mod_linear_min_rec(long long n, long long m, long long a, long long b) {
    if (a == 0) return b;
    if (2 * a <= m) {
        long long wraps = (long long)(((__int128)a * (n - 1) + b) / m);
        if (wraps == 0) return b;
        // The k-th wrap (k >= 1) lands on (b - k m) mod a.
        long long step = (a - m % a) % a, first = ((b - m) % a + a) % a;
        return min(b, mod_linear_min_rec(wraps, a, step, first));
    }
    long long c = m - a, last = (long long)(((__int128)a * (n - 1) + b) % m);
    // The k-th value before a wrap (k >= 0) is (b + k m) mod c, at x = (b + k m) / c < n.
    __int128 need = (__int128)c * n - b;
    if (need <= 0) return last;
    long long count = (long long)((need + m - 1) / m);
    return min(last, mod_linear_min_rec(count, c, m % c, b % c));
}

long long mod_linear_min(long long n, long long m, long long a, long long b) {
    assert(n >= 1 && m >= 1);
    a = (a % m + m) % m, b = (b % m + m) % m;
    return mod_linear_min_rec(n, m, a, b);
}

// Smallest x >= 0 with l <= a x mod m <= r (closed), for 0 <= a < m and 0 <= l <= r < m.
long long mod_linear_first_closed(long long m, long long a, long long l, long long r) {
    if (l == 0) return 0;
    if (a == 0) return -1;
    long long x = (l + a - 1) / a;
    if ((__int128)a * x <= r) return x;  // reached without wrapping
    // Otherwise [l, r] sits strictly inside one block of a. After y wraps the values are
    // a x - m y; some lands in [l, r] iff (m y) mod a is in [a - r % a, a - l % a].
    long long y = mod_linear_first_closed(a, m % a, a - r % a, a - l % a);
    if (y == -1) return -1;
    return (long long)(((__int128)m * y + l + a - 1) / a);  // smallest x with a x >= l + m y
}

long long mod_linear_first(long long m, long long a, long long b, long long l, long long r) {
    assert(m >= 1);
    l = max(l, 0LL), r = min(r, m);
    if (l >= r) return -1;
    a = (a % m + m) % m, b = (b % m + m) % m;
    // (a x + b) mod m in [l, r)  <=>  a x mod m in [l - b, r - b) taken mod m (may wrap).
    long long lo = ((l - b) % m + m) % m, hi = lo + (r - l) - 1;
    if (hi < m) return mod_linear_first_closed(m, a, lo, hi);
    long long x1 = mod_linear_first_closed(m, a, lo, m - 1);
    long long x2 = mod_linear_first_closed(m, a, 0, hi - m);
    if (x1 == -1) return x2;
    if (x2 == -1) return x1;
    return min(x1, x2);
}
