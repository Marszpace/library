/**
 * Title: Interval Map (ODT / Chtholly tree)
 * Description: Keeps a value for every point of [lo, hi) as maximal runs: each key of
 *   `runs` starts a run that lasts until the next key (the last key, hi, is a sentinel).
 *   assign overwrites a range with one run and merges it with equal neighbours.
 *   update splits at the range ends and lets f change each run in place.
 * Usage:
 *   IntervalMap<int, long long> im(0, n, 0);     // every point of [0, n) holds 0
 *   im.assign(l, r, v);                           // [l, r) := v
 *   im.get(x);                                    // value at x
 *   im.for_each(l, r, [&](int a, int b, const long long& v) { ... });  // runs in [l, r)
 *   im.update(l, r, [&](int a, int b, long long& v) { v += 5; });       // edit runs in place
 *   im.runs.size() - 1;                           // number of runs
 *   // set of disjoint intervals: V = bool, assign(l, r, true / false)
 * Complexity: assign, get O(log n); for_each / update O((k + 1) log n) for k runs touched.
 *   Every assign adds O(1) runs, so for_each after assigns is amortized O(log n) each
 *   (the classic "random assign" argument needs assigns to dominate).
 * Notes: V needs ==. update does not merge equal neighbours; a later assign will.
 */
#pragma once
#include <cassert>

template <class K, class V>
struct IntervalMap {
    K lo, hi;
    map<K, V> runs;

    IntervalMap(K lo_, K hi_, V init) : lo(lo_), hi(hi_) {
        runs.emplace(lo, init);
        runs.emplace(hi, init);  // sentinel; its value is never read
    }

    // makes x the start of a run (lo <= x <= hi) and returns it
    typename map<K, V>::iterator split(K x) {
        assert(!(x < lo) && !(hi < x));
        auto it = runs.lower_bound(x);
        if (it->first == x) return it;
        return runs.emplace_hint(it, x, prev(it)->second);
    }

    V get(K x) const {
        assert(!(x < lo) && x < hi);
        return prev(runs.upper_bound(x))->second;
    }

    void assign(K l, K r, V v) {
        if (!(l < r)) return;
        auto right = split(r), left = split(l);
        runs.erase(left, right);
        auto it = runs.emplace_hint(right, l, v);
        if (right->first != hi && right->second == v) runs.erase(right);
        if (it != runs.begin() && prev(it)->second == v) runs.erase(it);
    }

    template <class F>
    void for_each(K l, K r, F f) const {
        if (!(l < r)) return;
        for (auto it = prev(runs.upper_bound(l)); it->first < r; ++it) {
            auto nxt = next(it);
            f(max(it->first, l), min(nxt->first, r), it->second);
        }
    }

    template <class F>
    void update(K l, K r, F f) {
        if (!(l < r)) return;
        auto right = split(r);
        for (auto it = split(l); it != right; ++it) f(it->first, next(it)->first, it->second);
    }
};
