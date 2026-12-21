/**
 * Title: Slope Trick
 * Description: Convex piecewise-linear function f with integer breakpoints, stored as
 *   f(x) = min_f + sum_{l in L} max(0, l - x) + sum_{r in R} max(0, x - r), where every
 *   l <= every r. L is a max-heap and R a min-heap of breakpoints (a breakpoint repeated
 *   s times changes the slope by s); lazy offsets shift each heap as a whole.
 *   [top_left(), top_right()] is the set of minimizers (an empty heap means unbounded).
 * Usage:
 *   SlopeTrick<long long> f;                 // f = 0
 *   f.add_const(c);                          // f += c
 *   f.add_x_minus_a(a);                      // f += max(0, x - a)
 *   f.add_a_minus_x(a);                      // f += max(0, a - x)
 *   f.add_abs(a);                            // f += |x - a|
 *   f.prefix_min();                          // f(x) = min_{y <= x} f(y)
 *   f.suffix_min();                          // f(x) = min_{y >= x} f(y)
 *   f.sliding_window_min(a, b);              // f(x) = min_{x - b <= y <= x - a} f(y), a <= b
 *   f.shift(a);                              // f(x) = f(x - a)
 *   f.get_min();  f.eval(x);  f.top_left();  f.top_right();
 *   f.merge(g);                              // f += g (g is emptied); smaller-into-larger
 * Complexity: O(log n) per operation, eval O(n), merge O(|smaller| log n).
 * Notes: Classic use: min cost to make a sequence non-decreasing with cost |a_i - b_i|:
 *   for each a_i { f.prefix_min(); f.add_abs(a_i); } then f.get_min() (prefix_min first
 *   is a no-op on the empty function).
 */
#pragma once
#include <cassert>

template <class T>
struct SlopeTrick {
    T min_f = 0, add_l = 0, add_r = 0;
    vector<T> left, right;  // heaps of breakpoints minus the lazy offsets

    void push_left(T x) {
        left.push_back(x - add_l);
        push_heap(left.begin(), left.end());
    }
    void push_right(T x) {
        right.push_back(x - add_r);
        push_heap(right.begin(), right.end(), greater<T>());
    }
    T top_left() const { return left.front() + add_l; }   // needs !left.empty()
    T top_right() const { return right.front() + add_r; }  // needs !right.empty()
    T pop_left() {
        T x = top_left();
        pop_heap(left.begin(), left.end());
        left.pop_back();
        return x;
    }
    T pop_right() {
        T x = top_right();
        pop_heap(right.begin(), right.end(), greater<T>());
        right.pop_back();
        return x;
    }

    T get_min() const { return min_f; }
    void add_const(T c) { min_f += c; }

    void add_x_minus_a(T a) {
        if (!left.empty()) min_f += max(T(0), top_left() - a);
        push_left(a);  // then move the largest left breakpoint to the right side
        push_right(pop_left());
    }
    void add_a_minus_x(T a) {
        if (!right.empty()) min_f += max(T(0), a - top_right());
        push_right(a);
        push_left(pop_right());
    }
    void add_abs(T a) {
        add_x_minus_a(a);
        add_a_minus_x(a);
    }

    void prefix_min() { right.clear(); }
    void suffix_min() { left.clear(); }
    void sliding_window_min(T a, T b) {
        assert(a <= b);
        add_l += a, add_r += b;
    }
    void shift(T a) { sliding_window_min(a, a); }

    T eval(T x) const {
        T res = min_f;
        for (T l : left) res += max(T(0), l + add_l - x);
        for (T r : right) res += max(T(0), x - (r + add_r));
        return res;
    }

    void merge(SlopeTrick& o) {
        if (o.left.size() + o.right.size() > left.size() + right.size()) swap(*this, o);
        for (T l : o.left) add_a_minus_x(l + o.add_l);
        for (T r : o.right) add_x_minus_a(r + o.add_r);
        min_f += o.min_f;
        o = SlopeTrick();
    }
};
