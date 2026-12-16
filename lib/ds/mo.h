/**
 * Title: Mo's Algorithm (Hilbert order)
 * Description: Answers offline range queries [l, r) by moving a window one element at a time.
 *   The window [cur_l, cur_r) starts empty at 0; queries are visited along a Hilbert curve
 *   over (l, r). The window is always extended before it is shrunk, so cur_l <= cur_r.
 *   Callbacks receive the index of the element entering / leaving the window:
 *     add_left(i): i = cur_l - 1 joins on the left     add_right(i): i = cur_r joins on the right
 *     remove_left(i): i = cur_l leaves on the left     remove_right(i): i = cur_r - 1 leaves
 *     answer(q): the window is now exactly queries[q]
 * Usage:
 *   mo(n, queries,                        // queries: vector<pair<int, int>>, 0 <= l <= r <= n
 *      [&](int i) { add(i); }, [&](int i) { add(i); },
 *      [&](int i) { remove(i); }, [&](int i) { remove(i); },
 *      [&](int q) { ans[q] = current; });
 * Complexity: O(n sqrt(q)) callback calls (Hilbert order), plus O(q log q) sorting.
 */
#pragma once
#include <cassert>

// Position of (x, y) along the Hilbert curve on a 2^lg x 2^lg grid.
inline long long hilbert_order(int x, int y, int lg) {
    long long d = 0;
    for (int s = 1 << (lg - 1); s > 0; s >>= 1) {
        int rx = (x & s) > 0, ry = (y & s) > 0;
        d += (long long)s * s * ((3 * rx) ^ ry);
        if (ry == 0) {  // rotate the quadrant so the curve stays continuous
            if (rx == 1) x = s - 1 - x, y = s - 1 - y;
            swap(x, y);
        }
    }
    return d;
}

template <class AddL, class AddR, class RemL, class RemR, class Answer>
void mo(int n, const vector<pair<int, int>>& queries, AddL add_left, AddR add_right,
        RemL remove_left, RemR remove_right, Answer answer) {
    int q = (int)queries.size(), lg = 1;
    while ((1 << lg) <= n) lg++;
    vector<long long> key(q);
    for (int i = 0; i < q; i++) {
        auto [l, r] = queries[i];
        assert(0 <= l && l <= r && r <= n);
        key[i] = hilbert_order(l, r, lg);
    }
    vector<int> order(q);
    iota(order.begin(), order.end(), 0);
    sort(order.begin(), order.end(), [&](int a, int b) { return key[a] < key[b]; });
    int cur_l = 0, cur_r = 0;
    for (int i : order) {
        auto [l, r] = queries[i];
        while (cur_l > l) add_left(--cur_l);
        while (cur_r < r) add_right(cur_r++);
        while (cur_l < l) remove_left(cur_l++);
        while (cur_r > r) remove_right(--cur_r);
        answer(i);
    }
}
