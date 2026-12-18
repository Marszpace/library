/**
 * Title: Rolling Hash under Point Updates (Segment Tree)
 * Description: Forward and backward polynomial hashes (mod 2^61 - 1) of a sequence kept in
 *   a segment tree, so characters can change. get(l, r) equals RollingHash::get on the
 *   current string (same base and character mapping), and the backward hash gives
 *   palindrome checks.
 * Usage:
 *   HashSegTree hs(s);                    // string or vector<int>
 *   hs.set(i, c);                         // s[i] = c
 *   hs.get(l, r);                         // hash of s[l, r)
 *   hs.get_rev(l, r);                     // hash of reversed s[l, r)
 *   hs.is_palindrome(l, r);
 * Complexity: O(n) build; O(log n) per operation.
 * Notes: Probabilistic like RollingHash (collision <= L / 2^61 per comparison).
 */
#pragma once
#include "string/rolling-hash.h"
#include <cassert>

struct HashSegTree {
    using ull = unsigned long long;
    struct Node {
        ull fwd = 0, bwd = 0;
        int len = 0;
    };
    int n;
    vector<Node> t;  // iterative tree: leaves at [n, 2n)

    template <class S>
    HashSegTree(const S& s) : n((int)s.size()), t(2 * n) {
        RollingHash::pw(n);
        for (int i = 0; i < n; i++) t[n + i] = leaf(s[i]);
        for (int i = n - 1; i > 0; i--) t[i] = merge(t[2 * i], t[2 * i + 1]);
    }

    template <class C>
    void set(int i, C c) {
        assert(0 <= i && i < n);
        for (t[i += n] = leaf(c); i >>= 1;) t[i] = merge(t[2 * i], t[2 * i + 1]);
    }

    Node query(int l, int r) const {
        assert(0 <= l && l <= r && r <= n);
        Node left, right;
        for (l += n, r += n; l < r; l >>= 1, r >>= 1) {
            if (l & 1) left = merge(left, t[l++]);
            if (r & 1) right = merge(t[--r], right);
        }
        return merge(left, right);
    }
    ull get(int l, int r) const { return query(l, r).fwd; }
    ull get_rev(int l, int r) const { return query(l, r).bwd; }
    bool is_palindrome(int l, int r) const {
        Node x = query(l, r);
        return x.fwd == x.bwd;
    }

private:
    template <class C>
    static Node leaf(C c) {
        using U = make_unsigned_t<decay_t<C>>;
        ull v = (ull)(U)c % (RollingHash::MOD - 1) + 1;  // the same mapping as RollingHash
        return {v, v, 1};
    }
    // a then b: forward = a * B^|b| + b, backward = b_rev * B^|a| + a_rev
    static Node merge(const Node& a, const Node& b) {
        return {RollingHash::add(RollingHash::mul(a.fwd, RollingHash::pw(b.len)), b.fwd),
                RollingHash::add(RollingHash::mul(b.bwd, RollingHash::pw(a.len)), a.bwd), a.len + b.len};
    }
};
