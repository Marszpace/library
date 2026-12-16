/**
 * Title: Mo's Algorithm with Updates
 * Description: Offline range queries interleaved with point updates. Query q = {l, r, t}
 *   asks about the window [l, r) after the first t updates (0 <= t <= num_updates).
 *   The algorithm moves the window [cur_l, cur_r) and a time pointer:
 *     add(i) / remove(i): element i joins / leaves the window
 *     apply(j, cur_l, cur_r): apply update j (it is the next one in time)
 *     undo(j, cur_l, cur_r):  undo update j (it is the last applied one)
 *     answer(q): the window and time are exactly those of queries[q]
 *   apply / undo get the window so they can remove the old value and add the new one when
 *   the updated position lies inside it. A common trick: store update j as (pos, value) and
 *   swap value with a[pos] in both apply and undo.
 * Usage:
 *   mo_with_updates(n, queries, num_updates,    // queries: vector<array<int, 3>> {l, r, t}
 *                   add, remove, apply, undo, answer);
 * Complexity: O(n^(5/3)) callback calls for n ~ q ~ updates (blocks of n^(2/3)).
 */
#pragma once
#include <cassert>

template <class Add, class Rem, class Apply, class Undo, class Answer>
void mo_with_updates(int n, const vector<array<int, 3>>& queries, int num_updates, Add add,
                     Rem remove, Apply apply, Undo undo, Answer answer) {
    int q = (int)queries.size();
    int block = max(1, (int)pow(max(n, 1), 2.0 / 3));
    vector<int> order(q);
    iota(order.begin(), order.end(), 0);
    auto key = [&](int i) {
        auto [l, r, t] = queries[i];
        assert(0 <= l && l <= r && r <= n && 0 <= t && t <= num_updates);
        return array<int, 3>{l / block, r / block, t};
    };
    sort(order.begin(), order.end(), [&](int a, int b) { return key(a) < key(b); });
    int cur_l = 0, cur_r = 0, cur_t = 0;
    for (int i : order) {
        auto [l, r, t] = queries[i];
        while (cur_l > l) add(--cur_l);
        while (cur_r < r) add(cur_r++);
        while (cur_l < l) remove(cur_l++);
        while (cur_r > r) remove(--cur_r);
        while (cur_t < t) apply(cur_t++, cur_l, cur_r);
        while (cur_t > t) undo(--cur_t, cur_l, cur_r);
        answer(i);
    }
}
