/**
 * Title: Sliding Window Minimum / Maximum (monotone deque)
 * Description: For every window of k consecutive elements, the best element under a
 *   strict-weak "better" comparison (less<> for minimum, greater<> for maximum).
 * Usage:
 *   vector<int> mn = sliding_window(a, k);                    // minima of a[i..i+k)
 *   vector<int> mx = sliding_window(a, k, greater<int>());    // maxima
 *   vector<int> at = sliding_window_index(a, k);              // index of the (leftmost) best
 * Complexity: O(n).
 * Notes: The result has n - k + 1 entries (none if k > n); k must be >= 1.
 */
#pragma once
#include <cassert>

template <class T, class Better = less<T>>
vector<int> sliding_window_index(const vector<T>& a, int k, Better better = Better()) {
    assert(k >= 1);
    int n = (int)a.size();
    vector<int> res;
    // Indices in the current window that can still become the answer, best at the front.
    // An index is dropped once a later element is strictly better than it; ties are kept,
    // so the front is always the leftmost best element.
    deque<int> dq;
    for (int i = 0; i < n; i++) {
        while (!dq.empty() && better(a[i], a[dq.back()])) dq.pop_back();
        dq.push_back(i);
        if (dq.front() <= i - k) dq.pop_front();
        if (i >= k - 1) res.push_back(dq.front());
    }
    return res;
}

template <class T, class Better = less<T>>
vector<T> sliding_window(const vector<T>& a, int k, Better better = Better()) {
    vector<T> res;
    for (int i : sliding_window_index(a, k, better)) res.push_back(a[i]);
    return res;
}
