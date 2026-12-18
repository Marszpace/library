/**
 * Title: Floor Sums and the Universal Euclidean Algorithm
 * Description: floor_sum(n, m, a, b) = sum_{i=0}^{n-1} floor((a i + b) / m) for any signed
 *   a, b. universal_euclid generalizes it: walking x = 1..l under the line
 *   y = floor((p x + r) / q), it multiplies U once for each unit the line rises and then R,
 *   and returns the product of that word in any monoid. Choosing the monoid gives sums such
 *   as sum x^i y^j (floor_power_sums below) or sum A^x B^y for matrices A, B.
 * Usage:
 *   long long s = floor_sum(n, m, a, b);     // n >= 0, m >= 1; the result must fit
 *   auto t = floor_power_sums<mint>(n, a, b, c, k1, k2);
 *   // t[i][j] = sum_{x=0}^{n-1} x^i floor((a x + b) / c)^j, a, b >= 0, c >= 1 (0^0 = 1)
 *   S w = universal_euclid(p, q, r, l, U, R, op, e);  // p >= 0, 0 <= r < q, l >= 0;
 *   // op(S, S) -> S associative, e its identity. The word is the path of x = 1..l.
 * Complexity: floor_sum O(log m). universal_euclid O(log max(p, q, l)) products (the
 *   exponents of its powers telescope); floor_power_sums O((k1 k2 (k1 + k2)) log) on top.
 * Source: universal Euclid as in the OI-wiki "万能欧几里得" article.
 */
#pragma once
#include <cassert>

using ull = unsigned long long;

long long floor_sum(long long n, long long m, long long a, long long b) {
    assert(n >= 0 && m >= 1);
    ull ans = 0;  // unsigned: wrap-around is harmless as long as the true result fits
    long long a2 = ((a % m) + m) % m, b2 = ((b % m) + m) % m;
    ans += (ull)(n * (n - 1) / 2) * (ull)((a - a2) / m) + (ull)n * (ull)((b - b2) / m);
    ull un = n, um = m, ua = a2, ub = b2;  // now 0 <= a, b < m
    while (true) {
        if (ua >= um) ans += un * (un - 1) / 2 * (ua / um), ua %= um;
        if (ub >= um) ans += un * (ub / um), ub %= um;
        ull y_max = ua * un + ub;  // the line at x = n; count lattice points under it by
        if (y_max < um) break;     // swapping the axes: sum over y of the x range above y
        un = y_max / um, ub = y_max % um;
        swap(um, ua);
    }
    return (long long)ans;
}

template <class S, class Op>
S universal_euclid(long long p, long long q, long long r, long long l, S U, S R, Op op, S e) {
    assert(p >= 0 && 0 <= r && r < q && l >= 0);
    auto pw = [&](S x, long long k) {
        S res = e;
        for (; k; k >>= 1) {
            if (k & 1) res = op(res, x);
            if (k > 1) x = op(x, x);
        }
        return res;
    };
    if (l == 0) return e;
    if (p >= q) return universal_euclid(p % q, q, r, l, U, op(pw(U, p / q), R), op, e);
    long long m = (long long)(((__int128)p * l + r) / q);  // total rise over x in (0, l]
    if (m == 0) return pw(R, l);
    // Swap roles: the j-th U (j = 1..m) comes right after the R of x = ceil((q j - r) / p) - 1.
    long long tail = l - (long long)(((__int128)q * m - r - 1) / p);
    S mid = universal_euclid(q, p, (q - r - 1) % p, m - 1, R, U, op, e);
    return op(op(op(pw(R, (q - r - 1) / p), U), mid), pw(R, tail));
}

// t[i][j] = sum_{x=0}^{n-1} x^i floor((a x + b) / c)^j for i <= k1, j <= k2.
template <class T>
vector<vector<T>> floor_power_sums(long long n, long long a, long long b, long long c, int k1,
                                   int k2) {
    assert(n >= 0 && a >= 0 && b >= 0 && c >= 1 && k1 >= 0 && k2 >= 0);
    int k = max(k1, k2);
    vector<vector<T>> binom(k + 1, vector<T>(k + 1, T(0)));
    for (int i = 0; i <= k; i++) {
        binom[i][0] = T(1);
        for (int j = 1; j <= i; j++) binom[i][j] = binom[i - 1][j - 1] + binom[i - 1][j];
    }
    // A segment of the walk: cx R's, cy U's, and s[i][j] = sum over its R's of x^i y^j where
    // x and y count the R's and U's before that R inside the segment.
    struct Node {
        T cx, cy;
        vector<vector<T>> s;
    };
    auto make = [&](long long cx, long long cy) {
        return Node{T(cx), T(cy), vector<vector<T>>(k1 + 1, vector<T>(k2 + 1, T(0)))};
    };
    auto op = [&](const Node& A, const Node& B) {
        // Shift B's terms by (A.cx, A.cy): (x + dx)^i (y + dy)^j, binomially expanded.
        vector<T> px(k1 + 1, T(1)), py(k2 + 1, T(1));
        for (int i = 1; i <= k1; i++) px[i] = px[i - 1] * A.cx;
        for (int j = 1; j <= k2; j++) py[j] = py[j - 1] * A.cy;
        vector<vector<T>> mid(k1 + 1, vector<T>(k2 + 1, T(0)));
        for (int i = 0; i <= k1; i++)
            for (int u = 0; u <= i; u++)
                for (int j = 0; j <= k2; j++) mid[i][j] += binom[i][u] * px[i - u] * B.s[u][j];
        Node res{A.cx + B.cx, A.cy + B.cy, A.s};
        for (int i = 0; i <= k1; i++)
            for (int j = 0; j <= k2; j++)
                for (int v = 0; v <= j; v++) res.s[i][j] += binom[j][v] * py[j - v] * mid[i][v];
        return res;
    };
    Node e = make(0, 0), U = make(0, 1), R = make(1, 0);
    R.s[0][0] = T(1);
    if (n == 0) return e.s;
    // The R of x = 0, after floor(b / c) U's, then the walk of x = 1..n-1.
    Node head = e, base = U;  // U^(b / c), then the R of x = 0
    for (long long t = b / c; t; t >>= 1) {
        if (t & 1) head = op(head, base);
        if (t > 1) base = op(base, base);
    }
    head = op(head, R);
    return op(head, universal_euclid(a, c, b % c, n - 1, U, R, op, e)).s;
}
