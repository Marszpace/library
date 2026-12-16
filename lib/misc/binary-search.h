/**
 * Title: Binary Search on the Answer
 * Description: For a monotone predicate on [lo, hi):
 *   first_true: pred is false...false true...true  -> the first x with pred(x) true.
 *   last_true:  pred is true...true false...false  -> the last x with pred(x) true.
 *   The real-valued version halves the interval a fixed number of times.
 * Usage:
 *   long long x = first_true(0LL, (long long)2e18, [&](long long m) { return m * m >= n; });
 *   int y = last_true(0, n, [&](int i) { return a[i] <= v; });   // -1 if none
 *   double r = first_true_real(0.0, 1e9, [&](double m) { return f(m) >= 0; });
 * Complexity: O(log(hi - lo)) calls of pred; the real version makes iters calls (default 100).
 * Notes: first_true returns hi if pred is never true; last_true returns lo - 1 if pred is
 *   never true. pred is never called outside [lo, hi). Works for any integer type and any
 *   range, even [LLONG_MIN, LLONG_MAX), without overflow in the midpoint.
 */
#pragma once

// lo + (hi - lo) / 2 computed in unsigned arithmetic, so hi - lo cannot overflow.
template <class T>
T midpoint_floor(T lo, T hi) {
    using U = make_unsigned_t<T>;
    return T(U(lo) + (U(hi) - U(lo)) / 2);
}

template <class T, class P>
T first_true(T lo, T hi, P pred) {
    // Invariant: the answer is in [lo, hi]; pred(hi) is treated as true.
    while (lo < hi) {
        T mid = midpoint_floor(lo, hi);
        if (pred(mid)) {
            hi = mid;
        } else {
            lo = mid + 1;
        }
    }
    return lo;
}

template <class T, class P>
T last_true(T lo, T hi, P pred) {
    // Invariant: the answer is in [lo - 1, hi - 1]; pred(lo - 1) is treated as true.
    while (lo < hi) {
        T mid = midpoint_floor(lo, hi);
        if (pred(mid)) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    return lo - 1;
}

// Smallest x in [lo, hi] (up to precision) with pred(x) true, for pred false...true.
template <class P>
double first_true_real(double lo, double hi, P pred, int iters = 100) {
    for (int it = 0; it < iters; it++) {
        double mid = lo + (hi - lo) / 2;
        if (pred(mid)) {
            hi = mid;
        } else {
            lo = mid;
        }
    }
    return hi;
}
