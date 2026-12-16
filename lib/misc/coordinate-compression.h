/**
 * Title: Coordinate Compression
 * Description: Maps the distinct values of a list to 0..k-1, preserving order.
 * Usage:
 *   CoordCompress<long long> cc(a);       // or cc({...}); add more with cc.add(x) then cc.build()
 *   int k = cc.size();                    // number of distinct values
 *   int i = cc.index(x);                  // rank of x; x must be one of the values
 *   int j = cc.lower(x);                  // number of values < x (first index with value >= x)
 *   int u = cc.upper(x);                  // number of values <= x
 *   long long v = cc[i];                  // value with rank i
 *   vector<int> b = cc.compress(a);       // b[i] = cc.index(a[i])
 * Complexity: build O(n log n); each query O(log n).
 */
#pragma once
#include <cassert>

template <class T>
struct CoordCompress {
    vector<T> vals;

    CoordCompress() = default;
    CoordCompress(const vector<T>& v) : vals(v) { build(); }

    void add(const T& x) { vals.push_back(x); }
    void build() {
        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end());
    }

    int size() const { return (int)vals.size(); }
    const T& operator[](int i) const { return vals[i]; }

    int lower(const T& x) const { return int(lower_bound(vals.begin(), vals.end(), x) - vals.begin()); }
    int upper(const T& x) const { return int(upper_bound(vals.begin(), vals.end(), x) - vals.begin()); }
    int index(const T& x) const {
        int i = lower(x);
        assert(i < size() && vals[i] == x && "CoordCompress::index: value not present");
        return i;
    }

    vector<int> compress(const vector<T>& a) const {
        vector<int> b(a.size());
        for (size_t i = 0; i < a.size(); i++) b[i] = index(a[i]);
        return b;
    }
};
