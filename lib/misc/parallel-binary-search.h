/**
 * Title: Parallel Binary Search
 * Description: Answers many monotone "after how many updates does query i become true?"
 *   questions offline. Each round puts every unfinished query at the midpoint of its
 *   range, replays the updates once from a reset state, and checks each query when the
 *   replay reaches its midpoint. About log2(t) rounds.
 * Usage:
 *   // ans[i] = smallest k in [0, t] such that check(i) holds after updates 0..k-1,
 *   //          or t + 1 if it never does (check must be monotone in k)
 *   vector<int> ans = parallel_binary_search(q, t,
 *       [&] { dsu = DSU(n); },                      // reset to no updates
 *       [&](int k) { dsu.unite(eu[k], ev[k]); },    // apply update k
 *       [&](int i) { return dsu.same(qa[i], qb[i]); });  // query i true now?
 * Complexity: O(log t * (t * apply + q * check + q + t)).
 */
#pragma once

template <class Reset, class Apply, class Check>
vector<int> parallel_binary_search(int q, int t, Reset reset, Apply apply, Check check) {
    vector<int> lo(q, 0), hi(q, t + 1);  // the answer lies in [lo, hi]; hi = t + 1 means never
    vector<vector<int>> at(t + 1);       // queries to check after k updates
    while (true) {
        int last = -1;
        for (int i = 0; i < q; i++) {
            if (lo[i] == hi[i]) continue;
            int mid = (lo[i] + hi[i]) / 2;
            at[mid].push_back(i);
            last = max(last, mid);
        }
        if (last < 0) break;
        reset();
        for (int k = 0; k <= last; k++) {
            for (int i : at[k]) {
                if (check(i)) hi[i] = k;
                else lo[i] = k + 1;
            }
            at[k].clear();
            if (k < last) apply(k);
        }
    }
    return lo;
}
