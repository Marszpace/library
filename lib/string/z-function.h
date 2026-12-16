/**
 * Title: Z-Function
 * Description: z[i] = length of the longest common prefix of s and s[i..]. z[0] = n.
 * Usage:
 *   vector<int> z = z_function(s);            // s: string or vector<int>
 *   // occurrences of p in t: z_function(p + '#' + t), positions with z[i] >= |p|
 * Complexity: O(n).
 */
#pragma once

template <class S>
vector<int> z_function(const S& s) {
    int n = (int)s.size();
    vector<int> z(n);
    if (n > 0) z[0] = n;
    // [l, r) is the rightmost window found so far that matches a prefix of s.
    for (int i = 1, l = 0, r = 0; i < n; i++) {
        if (i < r) z[i] = min(r - i, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
        if (i + z[i] > r) l = i, r = i + z[i];
    }
    return z;
}
