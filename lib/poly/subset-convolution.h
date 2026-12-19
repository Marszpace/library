/**
 * Title: Subset Convolution
 * Description: c[S] = sum over T subset of S of a[T] b[S \ T] (disjoint union), for
 *   arrays of length 2^k. Ranked zeta transform: split a by popcount, take subset sums of
 *   each rank, multiply as polynomials in the rank, and invert. Only the ranks that can
 *   reach the answer are touched. Ranks are stored innermost, so memory is walked in order.
 * Usage:
 *   vector<T> c = subset_convolution(a, b);   // a.size() == b.size() == 2^k
 * Complexity: O(k^2 2^k) time, O(k 2^k) memory (k = 20: ~1 s, 2 x 88 MB for 4-byte T).
 */
#pragma once
#include <cassert>

template <class T>
vector<T> subset_convolution(const vector<T>& a, const vector<T>& b) {
    int n = (int)a.size();
    assert(a.size() == b.size() && (n & (n - 1)) == 0);
    int k = __builtin_ctz(n), r = k + 1;  // ranks 0..k
    vector<T> fa((size_t)n * r, T(0)), fb((size_t)n * r, T(0));
    for (int s = 0; s < n; s++) {
        int pc = __builtin_popcount(s);
        fa[(size_t)s * r + pc] = a[s], fb[(size_t)s * r + pc] = b[s];
    }
    // Forward: zeta over subsets for every rank at once. Rank i of S is nonzero only for
    // i <= |S|, so s ^ bit contributes ranks < |s|.
    for (auto* f : {&fa, &fb})
        for (int bit = 1; bit < n; bit <<= 1)
            for (int s = 0; s < n; s++) {
                if (!(s & bit)) continue;
                T* to = &(*f)[(size_t)s * r];
                const T* from = &(*f)[(size_t)(s ^ bit) * r];
                for (int i = 0, top = __builtin_popcount(s); i < top; i++) to[i] += from[i];
            }
    // Pointwise product of rank polynomials. The answer reads rank |S| at S, which the
    // inverse builds from subsets T of S: only ranks i >= |T| are needed at T.
    vector<T> prod(r);
    for (int s = 0; s < n; s++) {
        int top = __builtin_popcount(s);
        const T* x = &fa[(size_t)s * r];
        const T* y = &fb[(size_t)s * r];
        for (int i = top; i <= k; i++) {
            T acc = T(0);
            for (int j = max(0, i - top); j <= min(i, top); j++) acc += x[j] * y[i - j];
            prod[i] = acc;
        }
        copy(prod.begin() + top, prod.end(), fa.begin() + (size_t)s * r + top);
    }
    // Inverse (Moebius), again only on the ranks that can still reach the answer.
    for (int bit = 1; bit < n; bit <<= 1)
        for (int s = 0; s < n; s++) {
            if (!(s & bit)) continue;
            T* to = &fa[(size_t)s * r];
            const T* from = &fa[(size_t)(s ^ bit) * r];
            for (int i = __builtin_popcount(s); i <= k; i++) to[i] -= from[i];
        }
    vector<T> c(n);
    for (int s = 0; s < n; s++) c[s] = fa[(size_t)s * r + __builtin_popcount(s)];
    return c;
}
