/**
 * Title: Deque / Queue with Fold (two stacks)
 * Description: A deque of monoid elements that can report the fold of all elements in
 *   order (front to back) at any time. Use push_back + pop_front as a queue.
 *   The monoid is the same kind of struct as for SegTree: using T; e(); op(a, b).
 * Usage:
 *   FoldDeque<MonoidAffine<mint>> dq;        // e.g. from ds/monoids.h
 *   dq.push_back(x);  dq.push_front(x);  dq.pop_front();  dq.pop_back();
 *   dq.fold();                               // op(front, ..., back); e() if empty
 *   dq.size();  dq.empty();  dq.front();  dq.back();
 * Complexity: amortized O(1) per operation (a side that runs empty takes half of the other).
 */
#pragma once
#include <cassert>

template <class M>
struct FoldDeque {
    using T = typename M::T;
    // Deque order: fe.back(), ..., fe[0], be[0], ..., be.back().
    // ff[i] = fold of fe[i], fe[i-1], ..., fe[0];  bf[i] = fold of be[0], ..., be[i].
    vector<T> fe, ff, be, bf;

    int size() const { return int(fe.size() + be.size()); }
    bool empty() const { return size() == 0; }

    T fold() const {
        return M::op(ff.empty() ? M::e() : ff.back(), bf.empty() ? M::e() : bf.back());
    }
    void push_front(const T& x) {
        fe.push_back(x);
        ff.push_back(M::op(x, ff.empty() ? M::e() : ff.back()));
    }
    void push_back(const T& x) {
        be.push_back(x);
        bf.push_back(M::op(bf.empty() ? M::e() : bf.back(), x));
    }
    T front() const {
        assert(!empty());
        return fe.empty() ? be[0] : fe.back();
    }
    T back() const {
        assert(!empty());
        return be.empty() ? fe[0] : be.back();
    }
    void pop_front() {
        assert(!empty());
        if (fe.empty()) rebalance((size() + 1) / 2);  // move the front half of be into fe
        fe.pop_back(), ff.pop_back();
    }
    void pop_back() {
        assert(!empty());
        if (be.empty()) rebalance(size() / 2);  // keep size/2 in fe, move the rest into be
        be.pop_back(), bf.pop_back();
    }

private:
    // Rebuild both stacks so that the first `front_count` elements form the front stack.
    void rebalance(int front_count) {
        vector<T> all;  // elements in deque order
        all.reserve(size());
        for (int i = (int)fe.size() - 1; i >= 0; i--) all.push_back(fe[i]);
        for (auto& x : be) all.push_back(x);
        fe.clear(), ff.clear(), be.clear(), bf.clear();
        for (int i = front_count - 1; i >= 0; i--) push_front(all[i]);
        for (int i = front_count; i < (int)all.size(); i++) push_back(all[i]);
    }
};
