/**
 * Title: Interval Cover
 * Description: Fewest intervals whose union contains [lo, hi), with half-open intervals
 *   [l, r). Greedy: sort by left end; from the covered prefix [lo, cur), among the
 *   intervals starting at or before cur take the one reaching farthest.
 * Usage:
 *   vector<pair<long long, long long>> iv = {{0, 3}, {2, 6}, {5, 9}};
 *   optional<vector<int>> pick = interval_cover(0LL, 8LL, iv);  // indices, nullopt if impossible
 *   // lo >= hi gives an empty cover
 * Complexity: O(n log n).
 */
#pragma once

template <class T>
optional<vector<int>> interval_cover(T lo, T hi, const vector<pair<T, T>>& iv) {
    vector<int> ord(iv.size());
    iota(ord.begin(), ord.end(), 0);
    sort(ord.begin(), ord.end(), [&](int a, int b) { return iv[a].first < iv[b].first; });
    vector<int> res;
    T cur = lo;
    size_t i = 0;
    while (cur < hi) {
        int best = -1;  // reaching farthest among those starting at or before cur
        for (; i < ord.size() && !(cur < iv[ord[i]].first); i++)
            if (best < 0 || iv[best].second < iv[ord[i]].second) best = ord[i];
        if (best < 0 || !(cur < iv[best].second)) return nullopt;
        res.push_back(best);
        cur = iv[best].second;
    }
    return res;
}
