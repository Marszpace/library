/**
 * Title: Sum over Subsets (zeta / Mobius transforms)
 * Description: In-place transforms over masks 0..2^k - 1:
 *   subset_zeta:     a[S] = op over a[T], T subset of S   (default op: +)
 *   subset_mobius:   inverse of the + version
 *   superset_zeta:   a[S] = op over a[T], T superset of S
 *   superset_mobius: inverse of the + version
 *   op can be any commutative, associative operation (max, min, gcd, |, ...).
 * Usage:
 *   vector<long long> f(1 << k);
 *   subset_zeta(f);                          // sums over submasks
 *   subset_zeta(f, [](long long x, long long y) { return max(x, y); });
 *   subset_mobius(f);  superset_zeta(f);  superset_mobius(f);
 * Complexity: O(k 2^k).
 * Notes: The size must be a power of two. OR / AND convolution is zeta, pointwise product,
 *   Mobius (see poly/fwht.h); subset convolution (disjoint unions) is poly/subset-convolution.h.
 */
#pragma once
#include <cassert>

template <class T, class Op = plus<T>>
void subset_zeta(vector<T>& a, Op op = Op()) {
    int n = (int)a.size();
    assert((n & (n - 1)) == 0);
    for (int bit = 1; bit < n; bit <<= 1)
        for (int s = 0; s < n; s++)
            if (s & bit) a[s] = op(a[s], a[s ^ bit]);
}

template <class T>
void subset_mobius(vector<T>& a) {
    int n = (int)a.size();
    assert((n & (n - 1)) == 0);
    for (int bit = 1; bit < n; bit <<= 1)
        for (int s = 0; s < n; s++)
            if (s & bit) a[s] -= a[s ^ bit];
}

template <class T, class Op = plus<T>>
void superset_zeta(vector<T>& a, Op op = Op()) {
    int n = (int)a.size();
    assert((n & (n - 1)) == 0);
    for (int bit = 1; bit < n; bit <<= 1)
        for (int s = 0; s < n; s++)
            if (!(s & bit)) a[s] = op(a[s], a[s | bit]);
}

template <class T>
void superset_mobius(vector<T>& a) {
    int n = (int)a.size();
    assert((n & (n - 1)) == 0);
    for (int bit = 1; bit < n; bit <<= 1)
        for (int s = 0; s < n; s++)
            if (!(s & bit)) a[s] -= a[s | bit];
}
