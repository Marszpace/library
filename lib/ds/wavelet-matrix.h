/**
 * Title: Wavelet Matrix
 * Description: Static array with range order statistics: k-th smallest in a[l, r), how many
 *   values are < x (or in [lo, hi), or == x) in a[l, r), and the nearest values to x there.
 *   Values are compressed internally, so T can be any ordered type.
 * Usage:
 *   WaveletMatrix<int> wm(a);
 *   wm.kth_smallest(l, r, k);             // 0-based k < r - l
 *   wm.kth_largest(l, r, k);
 *   wm.count_less(l, r, x);               // #{i in [l, r) : a[i] < x}
 *   wm.count(l, r, lo, hi);               // #{i in [l, r) : lo <= a[i] < hi}
 *   wm.frequency(l, r, x);                // #{i in [l, r) : a[i] == x}
 *   wm.prev_value(l, r, x);               // largest a[i] < x, optional<T>
 *   wm.next_value(l, r, x);               // smallest a[i] >= x, optional<T>
 * Complexity: build O(n log n); every query O(log n) (plus O(log n) compression lookups).
 */
#pragma once
#include <cassert>

struct WaveletBitVector {
    vector<unsigned long long> bits;
    vector<int> pre;  // pre[b] = ones in words [0, b)

    WaveletBitVector(int n = 0) : bits(n / 64 + 1), pre(n / 64 + 2) {}
    void set(int i) { bits[i >> 6] |= 1ULL << (i & 63); }
    void build() {
        for (int b = 0; b < (int)bits.size(); b++) pre[b + 1] = pre[b] + __builtin_popcountll(bits[b]);
    }
    int rank1(int i) const {  // ones in [0, i)
        return pre[i >> 6] + __builtin_popcountll(bits[i >> 6] & ((1ULL << (i & 63)) - 1));
    }
    int rank0(int i) const { return i - rank1(i); }
};

template <class T>
struct WaveletMatrix {
    int n, levels;
    vector<T> vals;                  // sorted distinct values
    vector<WaveletBitVector> level;  // level[d]: bit levels-1-d of each element (level order)
    vector<int> zeros;               // zeros[d]: number of 0 bits on level d

    WaveletMatrix(const vector<T>& a) : n((int)a.size()), vals(a) {
        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end());
        levels = bit_width((unsigned)vals.size());  // every index <= |vals| fits
        vector<int> cur(n);
        for (int i = 0; i < n; i++) cur[i] = index(a[i]);
        level.assign(levels, WaveletBitVector(n));
        zeros.assign(levels, 0);
        for (int d = 0; d < levels; d++) {
            int bit = levels - 1 - d;
            vector<int> zero_part, one_part;
            for (int i = 0; i < n; i++) {
                if (cur[i] >> bit & 1) level[d].set(i), one_part.push_back(cur[i]);
                else zero_part.push_back(cur[i]);
            }
            level[d].build();
            zeros[d] = (int)zero_part.size();
            zero_part.insert(zero_part.end(), one_part.begin(), one_part.end());
            cur = std::move(zero_part);  // stable partition: zeros first
        }
    }

    T kth_smallest(int l, int r, int k) const {
        assert(0 <= l && l <= r && r <= n && 0 <= k && k < r - l);
        int res = 0;
        for (int d = 0; d < levels; d++) {
            int l0 = level[d].rank0(l), r0 = level[d].rank0(r);
            if (k < r0 - l0) {
                l = l0, r = r0;
            } else {
                k -= r0 - l0;
                res |= 1 << (levels - 1 - d);
                l = zeros[d] + (l - l0), r = zeros[d] + (r - r0);
            }
        }
        return vals[res];
    }

    T kth_largest(int l, int r, int k) const { return kth_smallest(l, r, r - l - 1 - k); }

    int count_less(int l, int r, const T& x) const { return count_below(l, r, index(x)); }

    int count(int l, int r, const T& lo, const T& hi) const {
        return lo < hi ? count_less(l, r, hi) - count_less(l, r, lo) : 0;
    }

    int frequency(int l, int r, const T& x) const {
        int i = index(x);
        if (i == (int)vals.size() || vals[i] != x) return 0;
        return count_below(l, r, i + 1) - count_below(l, r, i);
    }

    optional<T> prev_value(int l, int r, const T& x) const {
        int c = count_less(l, r, x);
        if (c == 0) return nullopt;
        return kth_smallest(l, r, c - 1);
    }

    optional<T> next_value(int l, int r, const T& x) const {
        int c = count_less(l, r, x);
        if (c == r - l) return nullopt;
        return kth_smallest(l, r, c);
    }

private:
    int index(const T& x) const { return int(lower_bound(vals.begin(), vals.end(), x) - vals.begin()); }

    // #{i in [l, r) : compressed a[i] < v}, for 0 <= v <= |vals|.
    int count_below(int l, int r, int v) const {
        assert(0 <= l && l <= r && r <= n);
        int res = 0;
        for (int d = 0; d < levels; d++) {
            int l0 = level[d].rank0(l), r0 = level[d].rank0(r);
            if (v >> (levels - 1 - d) & 1) {
                res += r0 - l0;
                l = zeros[d] + (l - l0), r = zeros[d] + (r - r0);
            } else {
                l = l0, r = r0;
            }
        }
        return res;
    }
};
