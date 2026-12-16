/**
 * Title: Mo's Algorithm with Rollback (add-only Mo)
 * Description: Mo's algorithm for structures that can add elements and roll back, but not
 *   remove (e.g. DSU, max of a window). Queries [l, r) are grouped by the block of l; within
 *   a block the right end only grows, and the part left of the block boundary is added after
 *   a snapshot and rolled back after each query. Callbacks:
 *     add(i): element i joins (right part in increasing i, left part in decreasing i)
 *     snapshot(): remember the current state     rollback(): return to the last snapshot
 *     reset(): make the structure empty (called once per block)
 *     answer(q): the structure holds exactly a[l, r) of queries[q]
 * Usage:
 *   mo_rollback(n, queries, add, snapshot, rollback, reset, answer);  // vector<pair<int, int>>
 * Complexity: O(n sqrt(q)) add calls (blocks of n / sqrt(q)); reset O(sqrt(q)) times.
 */
#pragma once
#include <cassert>

template <class Add, class Snap, class Roll, class Reset, class Answer>
void mo_rollback(int n, const vector<pair<int, int>>& queries, Add add, Snap snapshot,
                 Roll rollback, Reset reset, Answer answer) {
    int q = (int)queries.size();
    int block = max(1, (int)(n / max(1.0, sqrt((double)q))));
    vector<vector<int>> by_block(n / block + 1);
    for (int i = 0; i < q; i++) {
        auto [l, r] = queries[i];
        assert(0 <= l && l <= r && r <= n);
        by_block[l / block].push_back(i);
    }
    for (int b = 0; b < (int)by_block.size(); b++) {
        auto& ids = by_block[b];
        if (ids.empty()) continue;
        int block_end = min(n, (b + 1) * block);
        reset();
        vector<int> large;
        for (int i : ids) {
            auto [l, r] = queries[i];
            if (r > block_end) {
                large.push_back(i);
                continue;
            }
            snapshot();  // short query: build it from scratch
            for (int j = l; j < r; j++) add(j);
            answer(i);
            rollback();
        }
        auto by_r = [&](int x, int y) { return queries[x].second < queries[y].second; };
        sort(large.begin(), large.end(), by_r);
        int cur_r = block_end;
        for (int i : large) {
            auto [l, r] = queries[i];
            while (cur_r < r) add(cur_r++);
            snapshot();
            for (int j = block_end - 1; j >= l; j--) add(j);
            answer(i);
            rollback();
        }
    }
}
