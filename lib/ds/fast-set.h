/**
 * Title: Fast Set (64-ary bitset tree)
 * Description: Set of integers in [0, n) with insert, erase, membership and successor /
 *   predecessor queries. Level 0 is a bitset of the elements; each bit of level h+1 says
 *   whether the corresponding 64-bit word of level h is non-zero.
 * Usage:
 *   FastSet fs(n);
 *   fs.insert(i);  fs.erase(i);  fs.contains(i);
 *   fs.next(i);                           // smallest element >= i, or -1
 *   fs.prev(i);                           // largest element <= i, or -1
 * Complexity: O(log_64 n) per operation (4 levels for n = 1e7); n/64 words of memory.
 * Notes: next / prev accept any i (out-of-range values are clamped).
 */
#pragma once
#include <cassert>

struct FastSet {
    using ull = unsigned long long;
    int n;
    vector<vector<ull>> lv;  // lv[0]: elements; lv[h + 1]: non-empty words of lv[h]

    FastSet(int n_) : n(n_) {
        int m = n;
        do {
            lv.push_back(vector<ull>((m + 63) >> 6));
            m = (m + 63) >> 6;
        } while (m > 1);
    }

    bool contains(int i) const { return lv[0][i >> 6] >> (i & 63) & 1; }

    void insert(int i) {
        assert(0 <= i && i < n);
        for (auto& words : lv) {
            words[i >> 6] |= 1ULL << (i & 63);
            i >>= 6;
        }
    }

    void erase(int i) {
        assert(0 <= i && i < n);
        for (auto& words : lv) {
            words[i >> 6] &= ~(1ULL << (i & 63));
            if (words[i >> 6]) break;  // the word is still non-empty: parents unchanged
            i >>= 6;
        }
    }

    int next(int i) const {
        if (i >= n) return -1;
        i = max(i, 0);
        for (int h = 0; h < (int)lv.size(); h++) {
            if ((i >> 6) == (int)lv[h].size()) break;
            ull d = lv[h][i >> 6] >> (i & 63);
            if (!d) {
                i = (i >> 6) + 1;
                continue;
            }
            i += __builtin_ctzll(d);
            for (int g = h - 1; g >= 0; g--) i = (i << 6) + __builtin_ctzll(lv[g][i]);
            return i;
        }
        return -1;
    }

    int prev(int i) const {
        if (i < 0) return -1;
        i = min(i, n - 1);
        for (int h = 0; h < (int)lv.size(); h++) {
            if (i == -1) break;
            ull d = lv[h][i >> 6] << (63 - (i & 63));
            if (!d) {
                i = (i >> 6) - 1;
                continue;
            }
            i -= __builtin_clzll(d);
            for (int g = h - 1; g >= 0; g--) i = (i << 6) + 63 - __builtin_clzll(lv[g][i]);
            return i;
        }
        return -1;
    }
};
