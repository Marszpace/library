/**
 * Title: Binary Trie (xor multiset)
 * Description: Multiset of integers in [0, 2^BITS) stored bit by bit from the top. Besides
 *   insert / erase / count it answers, for any mask, questions about {y ^ mask : y in set}:
 *   min and max of y ^ x, the k-th smallest y ^ mask, and how many y ^ mask are < x.
 * Usage:
 *   BinaryTrie<30> tr;                    // values < 2^30; BITS <= 62
 *   tr.insert(x);  tr.insert(x, 3);  tr.erase(x);  tr.count(x);  tr.size();
 *   tr.min_xor(x);  tr.max_xor(x);         // min / max of y ^ x (set non-empty)
 *   tr.kth(k, mask);                      // k-th smallest (0-based) of y ^ mask
 *   tr.count_less(x, mask);               // #{y : (y ^ mask) < x}
 * Complexity: O(BITS) per operation; at most BITS new nodes per insert.
 * Notes: erase only decrements counts (nodes are kept); erase requires count(x) >= cnt.
 */
#pragma once
#include <cassert>

template <int BITS = 30>
struct BinaryTrie {
    vector<array<int, 2>> ch;  // children, 0 = absent (node 0 is the root)
    vector<int> cnt;           // number of values in the subtree

    BinaryTrie() : ch(1, {0, 0}), cnt(1, 0) {}

    int size() const { return cnt[0]; }

    void insert(long long x, int c = 1) {
        assert(0 <= x && x < (1LL << BITS));
        int v = 0;
        cnt[0] += c;
        for (int b = BITS - 1; b >= 0; b--) {
            int d = x >> b & 1;
            if (!ch[v][d]) {
                ch.push_back({0, 0}), cnt.push_back(0);
                ch[v][d] = (int)ch.size() - 1;
            }
            v = ch[v][d];
            cnt[v] += c;
        }
    }

    void erase(long long x, int c = 1) {
        assert(count(x) >= c);
        int v = 0;
        cnt[0] -= c;
        for (int b = BITS - 1; b >= 0; b--) v = ch[v][x >> b & 1], cnt[v] -= c;
    }

    int count(long long x) const {
        if (x < 0 || x >= (1LL << BITS)) return 0;
        int v = 0;
        for (int b = BITS - 1; b >= 0; b--) {
            v = ch[v][x >> b & 1];
            if (!v) return 0;
        }
        return cnt[v];
    }

    long long min_xor(long long x) const { return kth(0, x); }
    long long max_xor(long long x) const { return kth(size() - 1, x); }

    // k-th smallest (0-based) value of y ^ mask over the multiset.
    long long kth(int k, long long mask = 0) const {
        assert(0 <= k && k < size());
        int v = 0;
        long long res = 0;
        for (int b = BITS - 1; b >= 0; b--) {
            int m = mask >> b & 1;
            int lo = ch[v][m];  // the child whose values get bit b = 0 after the xor
            if (cnt_of(lo) > k) {
                v = lo;
            } else {
                k -= cnt_of(lo);
                v = ch[v][m ^ 1];
                res |= 1LL << b;
            }
        }
        return res;
    }

    // #{y : (y ^ mask) < x}.
    int count_less(long long x, long long mask = 0) const {
        if (x <= 0) return 0;
        if (x >= (1LL << BITS)) return size();
        int v = 0, res = 0;
        for (int b = BITS - 1; b >= 0; b--) {
            int m = mask >> b & 1;
            if (x >> b & 1) res += cnt_of(ch[v][m]), v = ch[v][m ^ 1];
            else v = ch[v][m];
            if (!v) break;  // empty subtree
        }
        return res;
    }

private:
    int cnt_of(int v) const { return v ? cnt[v] : 0; }
};
