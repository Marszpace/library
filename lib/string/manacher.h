/**
 * Title: Manacher's Algorithm
 * Description: Longest palindrome around every center. For 0 <= c < 2n - 1, pal[c] is the
 *   length of the longest palindrome centered at s[c / 2] (c even, odd length) or between
 *   s[c / 2] and s[c / 2 + 1] (c odd, even length, possibly 0).
 * Usage:
 *   vector<int> pal = manacher(s);            // s: string or vector<int>
 *   // s[l, r) (l < r) is a palindrome iff pal[l + r - 1] >= r - l
 * Complexity: O(n).
 */
#pragma once

template <class S>
vector<int> manacher(const S& s) {
    int n = (int)s.size();
    if (n == 0) return {};
    // Odd-length Manacher on t = s0 | s1 | ... | s_{n-1} (length 2n - 1), where the gaps '|'
    // only equal each other. d[i] = largest k with t[i-k+1, i+k-1] a palindrome.
    int m = 2 * n - 1;
    auto eq = [&](int i, int j) { return (i & 1) == (j & 1) && ((i & 1) || s[i / 2] == s[j / 2]); };
    vector<int> d(m), pal(m);
    for (int i = 0, l = 0, r = -1; i < m; i++) {
        int k = i > r ? 1 : min(d[l + r - i], r - i + 1);
        while (i - k >= 0 && i + k < m && eq(i - k, i + k)) k++;
        d[i] = k;
        if (i + k - 1 > r) l = i - k + 1, r = i + k - 1;
        int lo = i - k + 1, hi = i + k - 1;
        pal[i] = hi / 2 + 1 - (lo + 1) / 2;  // characters of s (even t-indices) in [lo, hi]
    }
    return pal;
}
