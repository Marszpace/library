/**
 * Title: GCD and LCM Convolution
 * Description: For a, b indexed 1..n (index 0 unused): gcd_convolution gives
 *   c[k] = sum over gcd(i, j) = k of a[i] b[j]; lcm_convolution gives the same over
 *   lcm(i, j) = k <= n. Sums over multiples (gcd) or divisors (lcm) turn them into pointwise
 *   products, undone by the matching Moebius transform.
 * Usage:
 *   vector<T> c = gcd_convolution(a, b);   // a.size() == b.size() == n + 1
 *   vector<T> d = lcm_convolution(a, b);
 * Complexity: O(n log log n).
 */
#pragma once
#include "number-theory/dirichlet.h"
#include <cassert>

template <class T>
vector<T> gcd_convolution(vector<T> a, vector<T> b) {
    assert(a.size() == b.size() && !a.empty());
    multiple_zeta(a), multiple_zeta(b);  // A(d) = sum over multiples of d
    for (size_t i = 1; i < a.size(); i++) a[i] *= b[i];  // = sum over d | gcd(i, j)
    multiple_mobius(a);
    a[0] = T(0);
    return a;
}

template <class T>
vector<T> lcm_convolution(vector<T> a, vector<T> b) {
    assert(a.size() == b.size() && !a.empty());
    divisor_zeta(a), divisor_zeta(b);  // A(m) = sum over divisors of m
    for (size_t i = 1; i < a.size(); i++) a[i] *= b[i];  // = sum over lcm(i, j) | m
    divisor_mobius(a);
    a[0] = T(0);
    return a;
}
