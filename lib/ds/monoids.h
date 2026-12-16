/**
 * Title: Common Monoids and Lazy Specs
 * Description: Ready-made structs for SegTree (monoids) and LazySegTree (lazy specs).
 *   Monoids:    MonoidSum, MonoidMin, MonoidMax, MonoidMinIndex, MonoidMaxIndex,
 *               MonoidMinCount, MonoidAffine (composition of x -> a*x + b, left to right).
 *   Lazy specs: LazyAddSum, LazyAddMin, LazyAddMax, LazyAssignSum, LazyAssignMin,
 *               LazyAssignMax, LazyAffineSum.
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
 * Complexity: every operation O(1).
 * Notes: Tags of the assign specs are optional<V> (nullopt = no assignment).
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
