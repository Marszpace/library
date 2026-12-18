/**
 * Title: Lyndon Factorization and Minimal Rotation (Duval)
 * Description: A Lyndon word is strictly smaller than all its proper rotations. Every
 *   string splits uniquely into non-increasing Lyndon words; Duval's algorithm finds them
 *   in one pass. min_rotation runs the same scan on s + s.
 * Usage:
 *   vector<int> cuts = lyndon_factorization(s);  // 0 = a_0 < a_1 < ... < a_k = n
 *   int i = min_rotation(s);                    // s[i..] + s[..i) is the smallest rotation
 * Complexity: O(n) each. Works on string or vector<int>.
 * Notes: min_rotation returns the smallest such index i.
 */
#pragma once

template <class S>
vector<int> lyndon_factorization(const S& s) {
    int n = (int)s.size();
    vector<int> cuts = {0};
    for (int i = 0; i < n;) {
        // s[i, j) is a power of the Lyndon word s[i, i + j - k) followed by a prefix of it
        int j = i + 1, k = i;
        while (j < n && s[k] <= s[j]) k = s[k] < s[j] ? i : k + 1, j++;
        while (i <= k) i += j - k, cuts.push_back(i);
    }
    return cuts;
}

template <class S>
int min_rotation(const S& s) {
    int n = (int)s.size(), i = 0, ans = 0;
    while (i < n) {
        ans = i;
        int j = i + 1, k = i;
        while (j < 2 * n && s[k % n] <= s[j % n]) k = s[k % n] < s[j % n] ? i : k + 1, j++;
        while (i <= k) i += j - k;
    }
    return ans;
}
