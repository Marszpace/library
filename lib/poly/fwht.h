/**
 * Title: Walsh-Hadamard and Subset Transforms, Bitwise Convolutions
 * Description: Length-2^k transforms, one bit at a time.
 *   fwht_xor: a[S] <- sum_T (-1)^popcount(S & T) a[T] (inverse divides by 2^k).
 *   fwht_or (zeta over subsets): a[S] <- sum_{T subset of S} a[T]; inverse is Moebius.
 *   fwht_and (zeta over supersets): a[S] <- sum_{T superset of S} a[T].
 *   Each turns its convolution, c[i op j] += a[i] b[j], into a pointwise product.
 * Usage:
 *   vector<T> c = xor_convolution(a, b);   // also or_convolution, and_convolution
 *   fwht_xor(v, false);  fwht_xor(v, true);   // v.size() a power of two
 * Complexity: O(k 2^k).
 * Notes: T is a modint or an integer type (the xor inverse divides exactly then).
 */
#pragma once
#include <cassert>

template <class T>
void fwht_xor(vector<T>& a, bool inverse) {
    int n = (int)a.size();
    assert((n & (n - 1)) == 0);
    for (int len = 1; len < n; len <<= 1)
        for (int i = 0; i < n; i += 2 * len)
            for (int j = i; j < i + len; j++) {
                T u = a[j], v = a[j + len];
                a[j] = u + v, a[j + len] = u - v;
            }
    if (inverse && n > 1) {
        if constexpr (is_integral_v<T>) {
            for (auto& x : a) x /= n;
        } else {
            T inv_n = T(1) / T(n);
            for (auto& x : a) x *= inv_n;
        }
    }
}

template <class T>
void fwht_or(vector<T>& a, bool inverse) {
    int n = (int)a.size();
    assert((n & (n - 1)) == 0);
    for (int len = 1; len < n; len <<= 1)
        for (int i = 0; i < n; i += 2 * len)
            for (int j = i; j < i + len; j++) {
                if (inverse) a[j + len] -= a[j];
                else a[j + len] += a[j];
            }
}

template <class T>
void fwht_and(vector<T>& a, bool inverse) {
    int n = (int)a.size();
    assert((n & (n - 1)) == 0);
    for (int len = 1; len < n; len <<= 1)
        for (int i = 0; i < n; i += 2 * len)
            for (int j = i; j < i + len; j++) {
                if (inverse) a[j] -= a[j + len];
                else a[j] += a[j + len];
            }
}

// Shared driver: both inputs padded to the same power of two, transformed, multiplied.
template <class T, class F>
vector<T> bitwise_convolution(vector<T> a, vector<T> b, F transform) {
    int n = 1;
    while (n < (int)max(a.size(), b.size())) n <<= 1;
    a.resize(n, T(0)), b.resize(n, T(0));
    transform(a, false), transform(b, false);
    for (int i = 0; i < n; i++) a[i] *= b[i];
    transform(a, true);
    return a;
}

template <class T>
vector<T> xor_convolution(vector<T> a, vector<T> b) {
    return bitwise_convolution(move(a), move(b), [](vector<T>& v, bool inv) { fwht_xor(v, inv); });
}

template <class T>
vector<T> or_convolution(vector<T> a, vector<T> b) {
    return bitwise_convolution(move(a), move(b), [](vector<T>& v, bool inv) { fwht_or(v, inv); });
}

template <class T>
vector<T> and_convolution(vector<T> a, vector<T> b) {
    return bitwise_convolution(move(a), move(b), [](vector<T>& v, bool inv) { fwht_and(v, inv); });
}
