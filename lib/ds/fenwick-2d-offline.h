/**
 * Title: Offline 2D Fenwick Tree (compressed)
 * Description: Point add / rectangle sum where the points that will ever be updated are
 *   known in advance (coordinates can be huge or negative). Each Fenwick node over x keeps
 *   its own Fenwick tree over the sorted y's of the points it covers.
 *   Rectangles are half-open: x in [x1, x2), y in [y1, y2).
 * Usage:
 *   OfflineFenwick2D<long long> f;          // value type; coordinates are long long
 *   f.reserve(x, y);                        // every point that will ever get add()
 *   f.build();
 *   f.add(x, y, v);                         // (x, y) must have been reserved
 *   f.sum(x1, y1, x2, y2);                  // sum of points with x1 <= x < x2, y1 <= y < y2
 * Complexity: build O(k log k) for k reserved points; add / sum O(log^2 k); memory O(k log k).
 */
#pragma once
#include <cassert>

template <class T>
struct OfflineFenwick2D {
    using C = long long;
    vector<pair<C, C>> pts;
    vector<C> xs;               // distinct x's, sorted
    vector<vector<C>> ys;       // ys[i]: sorted distinct y's covered by x-node i (1-based)
    vector<vector<T>> t;

    void reserve(C x, C y) { pts.push_back({x, y}); }

    void build() {
        for (auto& p : pts) xs.push_back(p.first);
        sort(xs.begin(), xs.end());
        xs.erase(unique(xs.begin(), xs.end()), xs.end());
        int n = (int)xs.size();
        ys.assign(n + 1, {});
        sort(pts.begin(), pts.end(), [](auto& a, auto& b) { return a.second < b.second; });
        for (auto& [x, y] : pts) {
            for (int i = x_index(x) + 1; i <= n; i += i & -i) {
                if (ys[i].empty() || ys[i].back() != y) ys[i].push_back(y);
            }
        }
        t.resize(n + 1);
        for (int i = 1; i <= n; i++) t[i].assign(ys[i].size() + 1, T(0));
    }

    void add(C x, C y, T v) {
        int n = (int)xs.size();
        for (int i = x_index(x) + 1; i <= n; i += i & -i) {
            int j = int(lower_bound(ys[i].begin(), ys[i].end(), y) - ys[i].begin());
            assert(j < (int)ys[i].size() && ys[i][j] == y && "point was not reserved");
            for (j++; j < (int)t[i].size(); j += j & -j) t[i][j] += v;
        }
    }

    T sum(C x1, C y1, C x2, C y2) const {
        if (x1 >= x2 || y1 >= y2) return T(0);
        return prefix(x2, y1, y2) - prefix(x1, y1, y2);
    }

private:
    int x_index(C x) const {
        int i = int(lower_bound(xs.begin(), xs.end(), x) - xs.begin());
        assert(i < (int)xs.size() && xs[i] == x && "point was not reserved");
        return i;
    }
    // Sum over points with x < xr and y1 <= y < y2.
    T prefix(C xr, C y1, C y2) const {
        T s = T(0);
        for (int i = int(lower_bound(xs.begin(), xs.end(), xr) - xs.begin()); i > 0; i -= i & -i) {
            s += inner(i, y2) - inner(i, y1);
        }
        return s;
    }
    // Sum in x-node i over y < yr.
    T inner(int i, C yr) const {
        T s = T(0);
        for (int j = int(lower_bound(ys[i].begin(), ys[i].end(), yr) - ys[i].begin()); j > 0; j -= j & -j) {
            s += t[i][j];
        }
        return s;
    }
};
