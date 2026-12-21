/**
 * Title: Longest Increasing Subsequence
 * Description: One longest strictly increasing (or non-decreasing) subsequence, as indices.
 *   tail[len] holds the index of the smallest possible last element of an increasing
 *   subsequence of length len + 1; prev links rebuild the answer.
 * Usage:
 *   vector<int> idx = lis(a);                 // strictly increasing; idx ascending
 *   vector<int> idx = lis(a, false);          // non-decreasing
 *   int len = (int)lis(a).size();
 *   For longest decreasing: lis on negated values (or reversed comparison).
 * Complexity: O(n log n).
 */
#pragma once

template <class T>
vector<int> lis(const vector<T>& a, bool strict = true) {
    int n = (int)a.size();
    vector<int> tail, prev(n, -1);
    for (int i = 0; i < n; i++) {
        // first tail that a[i] can replace: >= a[i] (strict) or > a[i] (non-decreasing)
        auto it = strict ? lower_bound(tail.begin(), tail.end(), i, [&](int t, int x) { return a[t] < a[x]; })
                         : upper_bound(tail.begin(), tail.end(), i, [&](int x, int t) { return a[x] < a[t]; });
        int pos = (int)(it - tail.begin());
        if (pos > 0) prev[i] = tail[pos - 1];
        if (it == tail.end()) tail.push_back(i);
        else *it = i;
    }
    vector<int> res;
    for (int i = tail.empty() ? -1 : tail.back(); i != -1; i = prev[i]) res.push_back(i);
    reverse(res.begin(), res.end());
    return res;
}
