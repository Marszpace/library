/**
 * Title: Berlekamp-Massey
 * Description: Shortest linear recurrence of a sequence over a field T (Mint<p>, ...):
 *   returns c_1..c_d of minimum d with s_i = sum_{j=1..d} c_j s_{i-j} for all d <= i < N.
 *   If s satisfies some recurrence of order d, 2d terms are enough to find it.
 * Usage:
 *   vector<mint> c = berlekamp_massey(s);                 // c[j - 1] = c_j
 *   mint t = linear_recurrence_kth(s, c, k);              // with poly/bostan-mori.h
 * Complexity: O(N^2).
 * Notes: Typical use: compute the first 2d + 10 terms of a sequence known to satisfy a
 *   linear recurrence of order <= d (DP over a fixed automaton, matrix powers), then get
 *   the k-th term by Bostan-Mori. Needs a field (prime modulus); for a composite modulus
 *   see Reeds-Sloane.
 */
#pragma once

template <class T>
vector<T> berlekamp_massey(const vector<T>& s) {
    int n = (int)s.size(), len = 0, gap = 1;
    vector<T> cur{T(1)}, prev{T(1)};  // connection polynomials: sum_j cur[j] s_{i-j} = 0
    T prev_disc = 1;
    for (int i = 0; i < n; i++) {
        T disc = 0;
        for (int j = 0; j <= len; j++) disc += cur[j] * s[i - j];
        if (disc == T(0)) {
            gap++;
            continue;
        }
        // cur -= (disc / prev_disc) x^gap prev, which cancels the discrepancy at i.
        vector<T> saved = cur;
        T coef = disc / prev_disc;
        if (cur.size() < prev.size() + gap) cur.resize(prev.size() + gap, T(0));
        for (size_t j = 0; j < prev.size(); j++) cur[j + gap] -= coef * prev[j];
        if (2 * len <= i) {  // the length must grow: the old polynomial becomes prev
            len = i + 1 - len;
            if ((int)cur.size() < len + 1) cur.resize(len + 1, T(0));
            prev = saved, prev_disc = disc, gap = 1;
        } else {
            gap++;
        }
    }
    vector<T> c(len);
    for (int j = 1; j <= len; j++) c[j - 1] = -cur[j];
    return c;
}
