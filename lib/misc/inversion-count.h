/**
 * Title: Inversion Count
 * Description: Number of pairs i < j with a[i] > a[j], by merge sort: when an element of
 *   the right half is placed, every element still waiting in the left half is larger.
 *   Works for any type with <, without coordinate compression.
 * Usage:
 *   long long inv = count_inversions(a);     // a is taken by value (sorted internally)
 *   // adjacent swaps to sort a = inversions; Kendall tau distance of p, q = inversions of
 *   // q composed with p^-1
 * Complexity: O(n log n).
 */
#pragma once

template <class T>
long long count_inversions(vector<T> a) {
    int n = (int)a.size();
    vector<T> buf(n);
    long long inv = 0;
    for (int width = 1; width < n; width *= 2) {
        for (int l = 0; l + width < n; l += 2 * width) {
            int mid = l + width, r = min(n, l + 2 * width);
            int i = l, j = mid, k = l;
            while (i < mid || j < r) {
                if (j == r || (i < mid && !(a[j] < a[i]))) {
                    buf[k++] = a[i++];
                } else {
                    inv += mid - i;  // a[i..mid) are all > a[j]
                    buf[k++] = a[j++];
                }
            }
            copy(buf.begin() + l, buf.begin() + r, a.begin() + l);
        }
    }
    return inv;
}
