/**
 * Title: Permutation Tools
 * Description: Permutations of 0..n-1 as vectors, p maps i to p[i].
 *   perm_compose(p, q) applies q first, then p.
 *   perm_power works cycle by cycle, so any exponent costs O(n).
 *   perm_rank is the lexicographic index among all n! permutations (factorial number
 *   system), counting unused smaller values with a Fenwick tree. It is computed in any
 *   ring T: long long for n <= 20, a modint for larger n.
 * Usage:
 *   vector<int> r = perm_compose(p, q);      // r[i] = p[q[i]]
 *   perm_inverse(p);  perm_power(p, k);      // p^k, k may be negative
 *   vector<vector<int>> c = perm_cycles(p);  // each cycle from its smallest element, i -> p[i]
 *   perm_parity(p);                          // 0 even, 1 odd
 *   long long k = perm_rank(p);  mint km = perm_rank<mint>(p);
 *   vector<int> u = perm_unrank(n, k);       // inverse of perm_rank, n <= 20
 * Complexity: O(n) each, except perm_rank O(n log n) and perm_unrank O(n^2).
 */
#pragma once
#include "ds/fenwick-tree.h"
#include <cassert>

inline vector<int> perm_compose(const vector<int>& p, const vector<int>& q) {
    vector<int> r(q.size());
    for (size_t i = 0; i < q.size(); i++) r[i] = p[q[i]];
    return r;
}

inline vector<int> perm_inverse(const vector<int>& p) {
    vector<int> r(p.size());
    for (size_t i = 0; i < p.size(); i++) r[p[i]] = (int)i;
    return r;
}

inline vector<vector<int>> perm_cycles(const vector<int>& p) {
    int n = (int)p.size();
    vector<vector<int>> cycles;
    vector<bool> seen(n);
    for (int s = 0; s < n; s++) {
        if (seen[s]) continue;
        cycles.emplace_back();
        for (int v = s; !seen[v]; v = p[v]) seen[v] = true, cycles.back().push_back(v);
    }
    return cycles;
}

inline vector<int> perm_power(const vector<int>& p, long long k) {
    vector<int> r(p.size());
    for (auto& cyc : perm_cycles(p)) {
        long long len = (long long)cyc.size(), shift = ((k % len) + len) % len;
        for (size_t i = 0; i < cyc.size(); i++) r[cyc[i]] = cyc[(i + shift) % len];
    }
    return r;
}

inline int perm_parity(const vector<int>& p) { return int((p.size() - perm_cycles(p).size()) % 2); }

template <class T = long long>
T perm_rank(const vector<int>& p) {
    int n = (int)p.size();
    FenwickTree<int> used(n);
    T rank = T(0);
    for (int i = 0; i < n; i++) {
        int smaller_unused = p[i] - used.prefix(p[i]);
        rank = rank * T(n - i) + T(smaller_unused);  // Horner over the factorial base
        used.add(p[i], 1);
    }
    return rank;
}

inline vector<int> perm_unrank(int n, long long k) {
    assert(0 <= n && n <= 20);
    vector<long long> fact(n + 1, 1);
    for (int i = 1; i <= n; i++) fact[i] = fact[i - 1] * i;
    assert(0 <= k && k < fact[n]);
    vector<int> left(n), r;
    iota(left.begin(), left.end(), 0);
    for (int i = n - 1; i >= 0; i--) {
        int digit = int(k / fact[i]);
        k %= fact[i];
        r.push_back(left[digit]);
        left.erase(left.begin() + digit);
    }
    return r;
}
