/**
 * Title: Area of a Union of Rectangles
 * Description: Sweep a vertical line over the x coordinates. A segment tree over the
 *   compressed y intervals stores, per node, how many rectangles cover the whole node
 *   (never pushed down) and the covered length below it. A count > 0 means the whole
 *   node length is covered, otherwise sum the children.
 * Usage:
 *   vector<array<long long, 4>> rects;       // {l, d, r, u}: [l, r] x [d, u], l <= r, d <= u
 *   long long area = rectangle_union_area(rects);
 * Complexity: O(n log n).
 * Notes: The area must fit in long long (coordinates up to 1e9 are fine).
 */
#pragma once

inline long long rectangle_union_area(const vector<array<long long, 4>>& rects) {
    vector<long long> ys;
    vector<array<long long, 4>> events;  // {x, +1 / -1, d, u}
    for (auto& [l, d, r, u] : rects) {
        if (l == r || d == u) continue;
        ys.push_back(d), ys.push_back(u);
        events.push_back({l, 1, d, u});
        events.push_back({r, -1, d, u});
    }
    if (events.empty()) return 0;
    sort(ys.begin(), ys.end());
    ys.erase(unique(ys.begin(), ys.end()), ys.end());
    sort(events.begin(), events.end());
    int m = (int)ys.size() - 1;  // elementary intervals [ys[i], ys[i + 1])
    vector<int> cover(4 * m);
    vector<long long> len(4 * m);
    auto update = [&](auto& self, int node, int lo, int hi, int ql, int qr, int delta) -> void {
        if (qr <= lo || hi <= ql) return;
        if (ql <= lo && hi <= qr) {
            cover[node] += delta;
        } else {
            int mid = (lo + hi) / 2;
            self(self, 2 * node, lo, mid, ql, qr, delta);
            self(self, 2 * node + 1, mid, hi, ql, qr, delta);
        }
        if (cover[node] > 0) len[node] = ys[hi] - ys[lo];
        else len[node] = hi - lo == 1 ? 0 : len[2 * node] + len[2 * node + 1];
    };
    auto y_index = [&](long long y) { return int(lower_bound(ys.begin(), ys.end(), y) - ys.begin()); };
    long long area = 0;
    for (size_t i = 0; i < events.size(); i++) {
        auto [x, delta, d, u] = events[i];
        if (i > 0) area += len[1] * (x - events[i - 1][0]);
        update(update, 1, 0, m, y_index(d), y_index(u), (int)delta);
    }
    return area;
}
