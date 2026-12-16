/**
 * Title: Common Monoids and Lazy Specs
 * Description: Ready-made structs for SegTree (monoids) and LazySegTree (lazy specs).
 *   Monoids:    MonoidSum, MonoidMin, MonoidMax, MonoidMinIndex, MonoidMaxIndex,
 *               MonoidMinCount, MonoidAffine (composition of x -> a*x + b, left to right).
 *   Lazy specs: LazyAddSum, LazyAddMin, LazyAddMax, LazyAssignSum, LazyAssignMin,
 *               LazyAssignMax, LazyAffineSum, LazyNone<M> (any monoid M, no tags).
 *   Beats specs (use LazySegTree's fail hook):
 *     LazyChminChmaxAddSum: range chmin / chmax / add / assign; query sum, min and max.
 *     LazyModSum:           range a[i] %= m; query sum and max.
 *   Sum-type specs use SumLen{sum, len} nodes: build leaves with SumLen<V>::leaf(value).
 * Usage:
 *   SegTree<MonoidMax<int>> st(a);
 *   SegTree<MonoidAffine<mint>> comp(fs);          // fs[i] = {a, b}; query(l, r) = f_{r-1} o ... o f_l
 *   MonoidAffine<mint>::eval(comp.query(l, r), x);
 *   SegTree<MonoidMinIndex<long long>> mi(vals);   // leaves {value, index}; ties -> smaller index
 *   vector<SumLen<long long>> leaves(n);  leaves[i] = SumLen<long long>::leaf(a[i]);
 *   LazySegTree<LazyAffineSum<mint>> st(leaves);   st.apply(l, r, {b, c});   // x -> b*x + c
 *   st.query(l, r).sum;
 *   LazySegTree<LazyAssignMin<int>> as(a);         st.apply(l, r, 5);        // assign 5
 *   using B = LazyChminChmaxAddSum<long long>;
 *   vector<B::T> bl(n);  bl[i] = B::leaf(a[i]);    LazySegTree<B> bt(bl);
 *   bt.apply(l, r, B::chmin(x));  // also B::chmax(x), B::add(x), B::assign(x)
 *   auto s = bt.query(l, r);      // s.sum, s.max1, s.min1 (s.maxc / s.minc: how many)
 *   using M = LazyModSum<long long>;               // leaves M::leaf(a[i])
 *   mt.apply(l, r, m);  mt.set(p, M::leaf(v));  mt.query(l, r).sum;
 * Complexity: every operation O(1). The beats specs make the tree amortized:
 *   O(log^2 n) per operation for LazyChminChmaxAddSum (O(log n) if there are no adds),
 *   O(log n log V) per element overall for LazyModSum (each a[i] %= m with m <= a[i] at least
 *   halves a[i]; point sets add a fresh budget).
 * Notes: Tags of the assign specs are optional<V> (nullopt = no assignment).
 *   LazyChminChmaxAddSum: values and sums must fit in V and stay strictly inside
 *   (-numeric_limits<V>::max(), numeric_limits<V>::max()), which are used as sentinels.
 *   LazyModSum: values must be non-negative, moduli positive.
 */
#pragma once

template <class V>
struct MonoidSum {
    using T = V;
    static T e() { return T(0); }
    static T op(const T& a, const T& b) { return a + b; }
};

template <class V>
struct MonoidMin {
    using T = V;
    static T e() { return numeric_limits<V>::max(); }
    static T op(const T& a, const T& b) { return min(a, b); }
};

template <class V>
struct MonoidMax {
    using T = V;
    static T e() { return numeric_limits<V>::lowest(); }
    static T op(const T& a, const T& b) { return max(a, b); }
};

// {value, index}; the smallest value wins, ties go to the smaller index.
template <class V>
struct MonoidMinIndex {
    using T = pair<V, int>;
    static T e() { return {numeric_limits<V>::max(), INT_MAX}; }
    static T op(const T& a, const T& b) { return min(a, b); }
};

// {value, index}; the largest value wins, ties go to the smaller index.
template <class V>
struct MonoidMaxIndex {
    using T = pair<V, int>;
    static T e() { return {numeric_limits<V>::lowest(), INT_MAX}; }
    static T op(const T& a, const T& b) {
        if (a.first != b.first) return a.first > b.first ? a : b;
        return a.second < b.second ? a : b;
    }
};

// {minimum, number of positions attaining it}. Leaves: {value, 1}.
template <class V>
struct MonoidMinCount {
    using T = pair<V, long long>;
    static T e() { return {numeric_limits<V>::max(), 0}; }
    static T op(const T& a, const T& b) {
        if (a.first != b.first) return a.first < b.first ? a : b;
        return {a.first, a.second + b.second};
    }
};

// Affine maps x -> a*x + b as {a, b}; op(f, g) = "apply f, then g".
template <class V>
struct MonoidAffine {
    using T = pair<V, V>;
    static T e() { return {V(1), V(0)}; }
    static T op(const T& f, const T& g) { return {f.first * g.first, f.second * g.first + g.second}; }
    static V eval(const T& f, const V& x) { return f.first * x + f.second; }
};

// Node of sum-type lazy specs: the sum and the number of elements it covers.
template <class V>
struct SumLen {
    V sum, len;
    static SumLen leaf(const V& v) { return {v, V(1)}; }
};

template <class V>
struct LazyAddSum {
    using T = SumLen<V>;
    using F = V;
    static T e() { return {V(0), V(0)}; }
    static T op(const T& a, const T& b) { return {a.sum + b.sum, a.len + b.len}; }
    static F id() { return V(0); }
    static F compose(const F& f, const F& g) { return f + g; }
    static T apply(const F& f, const T& x) { return {x.sum + f * x.len, x.len}; }
};

template <class V>
struct LazyAddMin {
    using T = V;
    using F = V;
    static T e() { return numeric_limits<V>::max(); }
    static T op(const T& a, const T& b) { return min(a, b); }
    static F id() { return V(0); }
    static F compose(const F& f, const F& g) { return f + g; }
    static T apply(const F& f, const T& x) { return x + f; }
};

template <class V>
struct LazyAddMax {
    using T = V;
    using F = V;
    static T e() { return numeric_limits<V>::lowest(); }
    static T op(const T& a, const T& b) { return max(a, b); }
    static F id() { return V(0); }
    static F compose(const F& f, const F& g) { return f + g; }
    static T apply(const F& f, const T& x) { return x + f; }
};

template <class V>
struct LazyAssignSum {
    using T = SumLen<V>;
    using F = optional<V>;
    static T e() { return {V(0), V(0)}; }
    static T op(const T& a, const T& b) { return {a.sum + b.sum, a.len + b.len}; }
    static F id() { return nullopt; }
    static F compose(const F& f, const F& g) { return f ? f : g; }
    static T apply(const F& f, const T& x) { return f ? T{*f * x.len, x.len} : x; }
};

template <class V>
struct LazyAssignMin {
    using T = V;
    using F = optional<V>;
    static T e() { return numeric_limits<V>::max(); }
    static T op(const T& a, const T& b) { return min(a, b); }
    static F id() { return nullopt; }
    static F compose(const F& f, const F& g) { return f ? f : g; }
    static T apply(const F& f, const T& x) { return f ? *f : x; }
};

template <class V>
struct LazyAssignMax {
    using T = V;
    using F = optional<V>;
    static T e() { return numeric_limits<V>::lowest(); }
    static T op(const T& a, const T& b) { return max(a, b); }
    static F id() { return nullopt; }
    static F compose(const F& f, const F& g) { return f ? f : g; }
    static T apply(const F& f, const T& x) { return f ? *f : x; }
};

// Tags {b, c}: x -> b*x + c.
template <class V>
struct LazyAffineSum {
    using T = SumLen<V>;
    using F = pair<V, V>;
    static T e() { return {V(0), V(0)}; }
    static T op(const T& a, const T& b) { return {a.sum + b.sum, a.len + b.len}; }
    static F id() { return {V(1), V(0)}; }
    static F compose(const F& f, const F& g) {  // f(g(x)) = f.b*(g.b*x + g.c) + f.c
        return {f.first * g.first, f.first * g.second + f.second};
    }
    static T apply(const F& f, const T& x) { return {f.first * x.sum + f.second * x.len, x.len}; }
};

// Segment tree beats (Ji Ruyi): tags x -> min(max(x + add, lo), hi), with lo <= hi.
// A node tracks the largest two distinct values (and how often the largest occurs), the same
// for the smallest, so a chmin/chmax touching only its extreme values can be absorbed;
// anything else fails and is pushed further down.
template <class V>
struct LazyChminChmaxAddSum {
    static constexpr V INF = numeric_limits<V>::max();
    struct T {
        V sum, len;
        V max1, max2, maxc;  // largest value, second largest distinct (-INF if none), count of max1
        V min1, min2, minc;  // smallest value, second smallest distinct (INF if none), count of min1
        bool failed;
    };
    struct F {
        V add, lo, hi;
    };
    static T leaf(V v) { return {v, 1, v, -INF, 1, v, INF, 1, false}; }
    static F add(V a) { return {a, -INF, INF}; }
    static F chmin(V x) { return {0, -INF, x}; }
    static F chmax(V x) { return {0, x, INF}; }
    static F assign(V x) { return {0, x, x}; }

    static T e() { return {0, 0, -INF, -INF, 0, INF, INF, 0, false}; }
    static T op(const T& a, const T& b) {
        T r{a.sum + b.sum, a.len + b.len, 0, 0, 0, 0, 0, 0, false};
        if (a.max1 == b.max1) r.max1 = a.max1, r.max2 = max(a.max2, b.max2), r.maxc = a.maxc + b.maxc;
        else if (a.max1 > b.max1) r.max1 = a.max1, r.max2 = max(a.max2, b.max1), r.maxc = a.maxc;
        else r.max1 = b.max1, r.max2 = max(a.max1, b.max2), r.maxc = b.maxc;
        if (a.min1 == b.min1) r.min1 = a.min1, r.min2 = min(a.min2, b.min2), r.minc = a.minc + b.minc;
        else if (a.min1 < b.min1) r.min1 = a.min1, r.min2 = min(a.min2, b.min1), r.minc = a.minc;
        else r.min1 = b.min1, r.min2 = min(a.min1, b.min2), r.minc = b.minc;
        return r;
    }
    static bool fail(const T& x) { return x.failed; }

    // x + a, keeping the sentinels fixed.
    static V shift(V x, V a) { return x == INF || x == -INF ? x : x + a; }
    static F id() { return {0, -INF, INF}; }
    // clamp(clamp(x + g.add, g.lo, g.hi) + f.add, f.lo, f.hi)
    //   = clamp(x + g.add + f.add, clamp(g.lo + f.add, f.lo, f.hi), clamp(g.hi + f.add, f.lo, f.hi))
    static F compose(const F& f, const F& g) {
        return {g.add + f.add, clamp(shift(g.lo, f.add), f.lo, f.hi),
                clamp(shift(g.hi, f.add), f.lo, f.hi)};
    }
    static T apply(const F& f, T x) {
        if (x.len == 0) return x;
        x.sum += f.add * x.len;
        x.max1 += f.add, x.min1 += f.add;
        x.max2 = shift(x.max2, f.add), x.min2 = shift(x.min2, f.add);
        if (f.lo > x.min1) {  // chmax: only the minimum may move
            if (f.lo >= x.min2) return x.failed = true, x;
            x.sum += (f.lo - x.min1) * x.minc;
            if (x.max1 == x.min1) x.max1 = f.lo;       // one distinct value
            else if (x.max2 == x.min1) x.max2 = f.lo;  // two distinct values
            x.min1 = f.lo;
        }
        if (f.hi < x.max1) {  // chmin: only the maximum may move
            if (f.hi <= x.max2) return x.failed = true, x;
            x.sum += (f.hi - x.max1) * x.maxc;
            if (x.min1 == x.max1) x.min1 = f.hi;
            else if (x.min2 == x.max1) x.min2 = f.hi;
            x.max1 = f.hi;
        }
        return x;
    }
};

// Range a[i] %= m (tag m), range sum and max. A modulus above the node's maximum changes
// nothing; otherwise only a leaf can apply it, internal nodes fail. Since a stored tag never
// changed its subtree, compose(f, g) = f is exact.
template <class V>
struct LazyModSum {
    struct T {
        V sum, max;
        bool is_leaf, failed;
    };
    using F = V;
    static T leaf(V v) { return {v, v, true, false}; }
    static T e() { return {0, 0, false, false}; }
    static T op(const T& a, const T& b) { return {a.sum + b.sum, max(a.max, b.max), false, false}; }
    static bool fail(const T& x) { return x.failed; }
    static F id() { return numeric_limits<V>::max(); }
    static F compose(const F& f, const F&) { return f; }
    static T apply(const F& m, T x) {
        if (x.max < m) return x;
        if (x.is_leaf) return leaf(x.max % m);
        x.failed = true;
        return x;
    }
};

// A monoid M as a lazy spec with no real tags, for structures that require one
// (ImplicitTreap, LinkCutTree) when only point updates are needed.
template <class M>
struct LazyNone {
    using T = typename M::T;
    using F = bool;
    static T e() { return M::e(); }
    static T op(const T& a, const T& b) { return M::op(a, b); }
    static F id() { return false; }
    static F compose(const F&, const F&) { return false; }
    static T apply(const F&, const T& x) { return x; }
};
