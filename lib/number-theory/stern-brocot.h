/**
 * Title: Stern-Brocot Tree and Fraction Binary Search
 * Description: Every positive reduced fraction is a node of the Stern-Brocot tree, the
 *   mediant of the bounds (l, r) of its subtree; the root 1/1 has bounds (0/1, 1/0). Paths
 *   from the root are run-length lists of 'L' / 'R' moves. The descendants of a node fill the
 *   open interval between its bounds. fraction_binary_search finds, for a predicate that is
 *   false then true as the fraction grows, the last false and first true fractions among
 *   p/q with 1 <= p, q <= n, by galloping along the tree.
 * Usage:
 *   SbPath path = sb_encode(a, b);        // a, b >= 1 coprime; {{'R', 2}, {'L', 1}, ...}
 *   auto [a2, b2] = sb_decode(path);
 *   auto [lo, hi] = sb_range(a, b);       // subtree bounds, fractions as {num, den}
 *   auto f = sb_lca(a, b, c, d);
 *   auto g = sb_ancestor(k, a, b);        // depth k (root has depth 0); nullopt if too deep
 *   auto [no, yes] = fraction_binary_search([&](long long p, long long q) {
 *       return p * y > x * q; }, n);      // last false / first true; 0/1, 1/0 if none
 * Complexity: encode, decode, lca, ancestor, range O(log max(a, b)); the binary search
 *   makes O(log n) predicate calls.
 * Notes: fractions up to 1e18 (n up to 1e18).
 */
#pragma once
#include <cassert>

using SbPath = vector<pair<char, long long>>;

SbPath sb_encode(long long a, long long b) {
    assert(a >= 1 && b >= 1);
    SbPath path;
    while (a != b) {  // going right from x/y leads into the tree of (x - y)/y, left: x/(y - x)
        if (a > b) {
            long long k = (a - 1) / b;
            path.push_back({'R', k}), a -= k * b;
        } else {
            long long k = (b - 1) / a;
            path.push_back({'L', k}), b -= k * a;
        }
    }
    assert(a == 1);  // a and b were coprime
    return path;
}

// Bounds {l, r} of the subtree reached by path; the node is the mediant l + r.
array<pair<long long, long long>, 2> sb_bounds(const SbPath& path) {
    pair<long long, long long> l{0, 1}, r{1, 0};
    for (auto [c, k] : path) {
        if (c == 'R') l = {l.first + k * r.first, l.second + k * r.second};
        else r = {r.first + k * l.first, r.second + k * l.second};
    }
    return {l, r};
}

pair<long long, long long> sb_decode(const SbPath& path) {
    auto [l, r] = sb_bounds(path);
    return {l.first + r.first, l.second + r.second};
}

array<pair<long long, long long>, 2> sb_range(long long a, long long b) {
    return sb_bounds(sb_encode(a, b));
}

pair<long long, long long> sb_lca(long long a, long long b, long long c, long long d) {
    SbPath p = sb_encode(a, b), q = sb_encode(c, d), common;
    for (size_t i = 0; i < min(p.size(), q.size()); i++) {
        if (p[i].first != q[i].first) break;
        common.push_back({p[i].first, min(p[i].second, q[i].second)});
        if (p[i].second != q[i].second) break;
    }
    return sb_decode(common);
}

optional<pair<long long, long long>> sb_ancestor(long long k, long long a, long long b) {
    SbPath prefix;
    for (auto [c, len] : sb_encode(a, b)) {
        if (k == 0) break;
        long long take = min(k, len);
        prefix.push_back({c, take}), k -= take;
    }
    if (k > 0) return nullopt;
    return sb_decode(prefix);
}

template <class Pred>
array<pair<long long, long long>, 2> fraction_binary_search(Pred pred, long long n) {
    assert(n >= 1);
    using i128 = __int128;
    pair<long long, long long> lo{0, 1}, hi{1, 0};  // invariant: pred(lo) false, pred(hi) true
    // Largest k >= 0 with ok(k), for ok monotone (true, ..., true, false, ...) and ok(0).
    auto gallop = [](auto ok) {
        long long k = 0, step = 1;
        while (ok(k + step)) k += step, step *= 2;
        while (step >>= 1)
            if (ok(k + step)) k += step;
        return k;
    };
    while (true) {
        // Walk right from lo toward hi while the fraction stays false, then left from hi.
        long long right = gallop([&](long long k) {
            i128 p = lo.first + (i128)k * hi.first, q = lo.second + (i128)k * hi.second;
            return p <= n && q <= n && !pred((long long)p, (long long)q);
        });
        lo = {lo.first + right * hi.first, lo.second + right * hi.second};
        long long left = gallop([&](long long k) {
            i128 p = hi.first + (i128)k * lo.first, q = hi.second + (i128)k * lo.second;
            return p <= n && q <= n && pred((long long)p, (long long)q);
        });
        hi = {hi.first + left * lo.first, hi.second + left * lo.second};
        if (right == 0 && left == 0) break;  // the mediant is out of bounds: lo, hi adjacent
    }
    return {lo, hi};
}
