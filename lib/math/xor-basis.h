/**
 * Title: XOR Linear Basis (with weights)
 * Description: Basis of the span over GF(2) of inserted 64-bit values. b[i] is the basis
 *   vector whose highest set bit is i (or 0). Optional weights: when two vectors compete
 *   for a pivot the heavier one stays, so the basis has maximum total weight, and the
 *   vectors with weight >= L span exactly the inserted values with weight >= L. With
 *   weight = index that answers "max xor of a subset of a[l..r]" for prefixes r, offline or
 *   online (one basis per prefix, copied as it grows).
 * Usage:
 *   XorBasis xb;
 *   xb.insert(x);                    // true if x was independent (the span grew)
 *   xb.insert(x, w);                 // weighted
 *   xb.dim;                          // dimension; the span has 2^dim elements
 *   xb.contains(x);                  // x in span
 *   xb.max_xor();  xb.max_xor(x);    // max of x ^ s over s in span
 *   xb.min_xor(x);                   // min of x ^ s over s in span
 *   xb.kth(k);                       // k-th smallest element of the span, 0-based (0 first)
 *   xb.max_xor(x, L);  xb.contains(x, L);   // only vectors with weight >= L
 *   xb.merge(other);
 * Complexity: insert, contains, max_xor, min_xor O(64); kth O(64^2); merge O(64^2).
 * Notes: For more than 64 bits, or to solve systems, use gauss-mod2 (BitMatrix).
 */
#pragma once
#include <cassert>

struct XorBasis {
    using ull = unsigned long long;
    static constexpr int BITS = 64;
    ull b[BITS] = {};
    long long weight[BITS] = {};
    int dim = 0;

    bool insert(ull x, long long w = 0) {
        for (int i = BITS - 1; i >= 0 && x; i--) {
            if (!(x >> i & 1)) continue;
            if (!b[i]) {
                b[i] = x, weight[i] = w, dim++;
                return true;
            }
            if (weight[i] < w) swap(b[i], x), swap(weight[i], w);  // keep the heavier one
            x ^= b[i];
        }
        return false;
    }

    bool contains(ull x, long long min_weight = LLONG_MIN) const {
        for (int i = BITS - 1; i >= 0 && x; i--)
            if (x >> i & 1) {
                if (!b[i] || weight[i] < min_weight) return false;
                x ^= b[i];
            }
        return true;
    }

    ull max_xor(ull x = 0, long long min_weight = LLONG_MIN) const {
        for (int i = BITS - 1; i >= 0; i--)
            if (b[i] && weight[i] >= min_weight && (x ^ b[i]) > x) x ^= b[i];
        return x;
    }

    ull min_xor(ull x) const {
        for (int i = BITS - 1; i >= 0; i--)
            if (b[i] && (x >> i & 1)) x ^= b[i];
        return x;
    }

    ull kth(ull k) const {
        assert(dim == BITS || k < (1ULL << dim));
        // Reduced basis: each pivot bit appears in exactly one vector. Then the span sorted
        // ascending is indexed by which reduced vectors are used, low pivots = low bits of k.
        ull r[BITS];
        copy(b, b + BITS, r);
        for (int i = 0; i < BITS; i++) {
            if (!r[i]) continue;
            for (int j = i + 1; j < BITS; j++)
                if (r[j] >> i & 1) r[j] ^= r[i];
        }
        ull res = 0;
        for (int i = 0, t = 0; i < BITS; i++) {
            if (!r[i]) continue;
            if (k >> t & 1) res ^= r[i];
            t++;
        }
        return res;
    }

    void merge(const XorBasis& o) {
        for (int i = 0; i < BITS; i++)
            if (o.b[i]) insert(o.b[i], o.weight[i]);
    }
};
