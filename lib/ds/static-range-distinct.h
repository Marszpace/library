/**
 * Title: Static Range Distinct Count (offline)
 * Description: For each query [l, r), the number of distinct values in a[l, r).
 *   Sweeps r from left to right keeping a 1 only at the last occurrence of each value seen so
 *   far; the answer for [l, r) is then the number of 1s in [l, r).
 * Usage:
 *   vector<int> ans = static_range_distinct(a, queries);  // queries: vector<pair<int, int>>
 * Complexity: O((n + q) log n).
 */
#pragma once
#include "ds/fenwick-tree.h"
#include <cassert>

template <class T>
vector<int> static_range_distinct(const vector<T>& a, const vector<pair<int, int>>& queries) {
    int n = (int)a.size(), q = (int)queries.size();
    vector<T> vals(a);
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    vector<vector<int>> by_r(n + 1);
    for (int i = 0; i < q; i++) {
        auto [l, r] = queries[i];
        assert(0 <= l && l <= r && r <= n);
        by_r[r].push_back(i);
    }
    FenwickTree<int> fw(n);
    vector<int> last(vals.size(), -1), ans(q);
    for (int r = 0; r <= n; r++) {
        for (int i : by_r[r]) ans[i] = fw.sum(queries[i].first, r);
        if (r == n) break;
        int v = int(lower_bound(vals.begin(), vals.end(), a[r]) - vals.begin());
        if (last[v] != -1) fw.add(last[v], -1);
        fw.add(r, 1);
        last[v] = r;
    }
    return ans;
}
