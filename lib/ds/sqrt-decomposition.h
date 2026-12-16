/**
 * Title: Sqrt Decomposition (block sequence template)
 * Description: A sequence cut into ~sqrt(n) blocks, each with its aggregate, a pending lazy
 *   tag and a pending reverse flag. Every range operation first cuts block boundaries at l
 *   and r (split_at), so it only ever touches whole blocks; blocks are rebuilt to size
 *   ~sqrt(n) once there are too many. Meant as an easy-to-edit template: to support a new
 *   query, change what a block stores in pull() and how whole blocks are updated.
 *   L is a lazy spec as in LazySegTree (ds/monoids.h; LazyNone<M> wraps a plain monoid);
 *   op need not be commutative.
 * Usage:
 *   SqrtSequence<LazyAffineSum<mint>> sq(leaves);   // vector<T>
 *   sq.insert(pos, x);  sq.erase(pos);  sq.size();
 *   sq.query(l, r);  sq.apply(l, r, f);  sq.reverse(l, r);
 *   sq.get(p);  sq.set(p, x);  sq.to_vector();
 * Complexity: amortized O(sqrt n) per operation (plus O(sqrt n) op / apply calls).
 * Notes: for plain sequence operations ImplicitTreap is much faster (dynamic sequence with
 *   affine updates at n = 1e6: ~9 s here vs ~3 s); use this when the block logic is custom.
 */
#pragma once
#include <cassert>

template <class L>
struct SqrtSequence {
    using T = typename L::T;
    using F = typename L::F;
    struct Block {
        vector<T> a;     // elements, before the pending reverse and tag below
        T sum, rsum;     // fold of the block in order and reversed (tag and reverse included)
        F lazy;          // pending for every element of a
        bool rev;        // a is stored reversed
    };
    int n;
    vector<Block> blocks;

    SqrtSequence(const vector<T>& a = {}) : n((int)a.size()) { rebuild(a); }

    int size() const { return n; }

    void insert(int pos, const T& x) {
        int i = split_at(pos);
        blocks.insert(blocks.begin() + i, make_block({x}));
        n++;
        maybe_rebuild();
    }

    void erase(int pos) {
        assert(0 <= pos && pos < n);
        int i = split_at(pos);
        split_at(pos + 1);  // block i is now exactly {a[pos]}
        blocks.erase(blocks.begin() + i);
        n--;
        maybe_rebuild();
    }

    T query(int l, int r) {
        auto [i, j] = range(l, r);
        T res = L::e();
        for (int k = i; k < j; k++) res = L::op(res, blocks[k].sum);
        maybe_rebuild();
        return res;
    }

    void apply(int l, int r, const F& f) {
        auto [i, j] = range(l, r);
        for (int k = i; k < j; k++) {
            Block& b = blocks[k];
            b.sum = L::apply(f, b.sum), b.rsum = L::apply(f, b.rsum);
            b.lazy = L::compose(f, b.lazy);
        }
        maybe_rebuild();
    }

    void reverse(int l, int r) {
        auto [i, j] = range(l, r);
        std::reverse(blocks.begin() + i, blocks.begin() + j);
        for (int k = i; k < j; k++) swap(blocks[k].sum, blocks[k].rsum), blocks[k].rev ^= 1;
        maybe_rebuild();
    }

    T get(int p) { return query(p, p + 1); }

    void set(int p, const T& x) {
        auto [i, j] = range(p, p + 1);
        push(blocks[i]);
        blocks[i].a[0] = x;
        pull(blocks[i]);
        maybe_rebuild();
    }

    vector<T> to_vector() {
        vector<T> out;
        for (Block& b : blocks) push(b), out.insert(out.end(), b.a.begin(), b.a.end());
        return out;
    }

private:
    Block make_block(vector<T> a) {
        Block b{std::move(a), L::e(), L::e(), L::id(), false};
        pull(b);
        return b;
    }

    void pull(Block& b) {  // b must have no pending reverse or tag
        b.sum = b.rsum = L::e();
        for (const T& x : b.a) b.sum = L::op(b.sum, x);
        for (int i = (int)b.a.size() - 1; i >= 0; i--) b.rsum = L::op(b.rsum, b.a[i]);
    }

    void push(Block& b) {
        if (b.rev) std::reverse(b.a.begin(), b.a.end()), b.rev = false;
        for (T& x : b.a) x = L::apply(b.lazy, x);
        b.lazy = L::id();
    }

    // Makes pos the start of a block; returns that block's index (blocks.size() if pos == n).
    int split_at(int pos) {
        assert(0 <= pos && pos <= n);
        int k = 0;
        while (k < (int)blocks.size() && pos >= (int)blocks[k].a.size()) {
            pos -= (int)blocks[k].a.size();
            k++;
        }
        if (k == (int)blocks.size() || pos == 0) return k;
        push(blocks[k]);
        vector<T> right(blocks[k].a.begin() + pos, blocks[k].a.end());
        blocks[k].a.resize(pos);
        pull(blocks[k]);
        blocks.insert(blocks.begin() + k + 1, make_block(std::move(right)));
        return k + 1;
    }

    pair<int, int> range(int l, int r) {
        assert(0 <= l && l <= r && r <= n);
        int i = split_at(l);
        return {i, split_at(r)};  // splitting at r only inserts blocks after index i
    }

    static int ideal_block(int m) { return max(1, (int)sqrt((double)m)); }

    void maybe_rebuild() {
        if ((int)blocks.size() > 2 * (n / ideal_block(n) + 1) + 4) rebuild(to_vector());
    }

    void rebuild(const vector<T>& a) {
        blocks.clear();
        int m = (int)a.size(), b = ideal_block(m);
        for (int i = 0; i < m; i += b)
            blocks.push_back(make_block(vector<T>(a.begin() + i, a.begin() + min(m, i + b))));
    }
};
