/**
 * Title: Weighted DSU (Union-Find with Potentials)
 * Description: Maintains unknown values a[0..n) under constraints "a[u] = a[v] * x" in a
 *   group (written additively for the default: a[u] = a[v] + x). Detects contradictions
 *   and answers diff(u, v) = a[v]^-1 * a[u] (additively: a[u] - a[v]).
 *   The group may be non-commutative: provide a struct G with
 *     using T;  static T id();  static T op(T a, T b);  static T inv(T a);   (T needs ==)
 * Usage:
 *   WeightedDSU<> d(n);                          // additive long long potentials
 *   d.unite(u, v, x);       // impose a[u] = a[v] + x; false if it contradicts earlier facts
 *   if (d.same(u, v)) d.diff(u, v);              // a[u] - a[v]
 *   struct XorGroup {                            // a custom group, e.g. xor
 *       using T = int;
 *       static T id() { return 0; }
 *       static T op(T a, T b) { return a ^ b; }
 *       static T inv(T a) { return a; }
 *   };
 *   WeightedDSU<XorGroup> dx(n);
 * Complexity: amortized O(log n) per operation (union by size + path compression).
 * Notes: A failed unite (contradiction) changes nothing.
 */
#pragma once
#include <cassert>

// CUSTOMIZE: the group. Default: integers under addition.
template <class V>
struct PotentialAdd {
    using T = V;
    static T id() { return T(0); }
    static T op(const T& a, const T& b) { return a + b; }
    static T inv(const T& a) { return -a; }
};

template <class G = PotentialAdd<long long>>
struct WeightedDSU {
    using T = typename G::T;
    vector<int> p;  // p[x] < 0: root with size -p[x]
    vector<T> pot;  // a[x] = a[parent] * pot[x]

    WeightedDSU(int n = 0) : p(n, -1), pot(n, G::id()) {}

    int find(int x) {
        if (p[x] < 0) return x;
        int r = find(p[x]);
        // After the recursive call p[x]'s potential is relative to the root.
        pot[x] = G::op(pot[p[x]], pot[x]);
        return p[x] = r;
    }
    bool same(int a, int b) { return find(a) == find(b); }
    int size(int x) { return -p[find(x)]; }

    // a[v]^-1 * a[u]; u and v must be in the same set.
    T diff(int u, int v) {
        assert(same(u, v));
        return G::op(G::inv(pot[v]), pot[u]);
    }

    // Impose a[u] = a[v] * x. Returns false (and changes nothing) on a contradiction.
    bool unite(int u, int v, T x) {
        int ru = find(u), rv = find(v);
        if (ru == rv) return diff(u, v) == x;
        // a[u] = a[ru] * pu and a[v] = a[rv] * pv, so a[ru] = a[rv] * (pv * x * pu^-1).
        T w = G::op(G::op(pot[v], x), G::inv(pot[u]));
        if (p[ru] < p[rv]) {  // ru is larger: hang rv under ru with a[rv] = a[ru] * w^-1
            swap(ru, rv);
            w = G::inv(w);
        }
        p[rv] += p[ru];
        p[ru] = rv;
        pot[ru] = w;
        return true;
    }
};
