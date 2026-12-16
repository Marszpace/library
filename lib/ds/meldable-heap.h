/**
 * Title: Meldable Heap (leftist heap, optionally persistent)
 * Description: Many heaps in one node pool, each identified by its root (0 = empty heap).
 *   top() is the smallest element under Cmp (pass greater<T> for a max-heap). With
 *   Persistent = true no node is ever modified: every operation returns a new root and all
 *   old roots stay valid (e.g. for k shortest paths).
 * Usage:
 *   MeldableHeap<long long> h;                 // MeldableHeap<T, Cmp, true>: persistent
 *   int a = 0, b = 0;                          // two empty heaps
 *   a = h.push(a, 5);  b = h.push(b, 3);
 *   a = h.meld(a, b);                          // non-persistent: b must not be used any more
 *   h.top(a);  a = h.pop(a);  h.size(a);  h.empty(a);
 * Complexity: O(log n) per push / pop / meld; each creates O(log n) nodes when persistent,
 *   one node per push otherwise.
 * Notes: T must be default-constructible (for the null node).
 */
#pragma once
#include <cassert>

template <class T, class Cmp = less<T>, bool Persistent = false>
struct MeldableHeap {
    struct Node {
        T val;
        int l, r;
        int dist;  // distance to the nearest empty child along right links; dist(l) >= dist(r)
        int size;
    };
    vector<Node> t;
    Cmp cmp;

    MeldableHeap(Cmp cmp_ = Cmp()) : cmp(cmp_) { t.push_back(Node{T(), 0, 0, 0, 0}); }

    int make(const T& x) {
        t.push_back(Node{x, 0, 0, 1, 1});
        return (int)t.size() - 1;
    }

    int meld(int a, int b) {
        if (!a || !b) return a | b;
        if (cmp(t[b].val, t[a].val)) swap(a, b);
        if (Persistent) {
            t.push_back(t[a]);
            a = (int)t.size() - 1;
        }
        int r = meld(t[a].r, b);  // may reallocate t: index again below
        t[a].r = r;
        if (t[t[a].l].dist < t[r].dist) swap(t[a].l, t[a].r);
        t[a].dist = t[t[a].r].dist + 1;
        t[a].size = t[t[a].l].size + t[t[a].r].size + 1;
        return a;
    }

    int push(int root, const T& x) { return meld(root, make(x)); }

    const T& top(int root) const {
        assert(root);
        return t[root].val;
    }

    int pop(int root) {
        assert(root);
        return meld(t[root].l, t[root].r);
    }

    int size(int root) const { return t[root].size; }
    bool empty(int root) const { return root == 0; }
};
