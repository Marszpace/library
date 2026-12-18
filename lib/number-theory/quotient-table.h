/**
 * Title: Table Indexed by the Quotients floor(n / i)
 * Description: The set Q_n = {floor(n / i) : 1 <= i <= n} has about 2 sqrt(n) values; prefix
 *   sums of multiplicative functions (Lucy, min_25, Du's sieve, Dirichlet products) live on
 *   it. Values v <= sq = floor(sqrt n) are stored at lo[v], values v > sq at hi[n / v]
 *   (an index <= sq as well). Every v <= sq is in Q_n.
 * Usage:
 *   QuotientTable<long long> t(n);
 *   t[v] = 5;                       // v in Q_n (or any 1 <= v <= sq)
 *   for (long long v : t.keys()) t[v] = v * (v + 1) / 2;   // ascending
 *   t.size();                       // |Q_n|
 * Complexity: O(sqrt n) memory; O(1) access (one division for large v).
 */
#pragma once
#include <cassert>

template <class T>
struct QuotientTable {
    long long n, sq;
    vector<T> lo, hi;  // lo[v] for 1 <= v <= sq; hi[i] holds v = n / i for 1 <= i <= n / (sq + 1)

    explicit QuotientTable(long long n_) : n(n_), sq((long long)sqrtl((long double)n_)) {
        assert(n >= 1);
        while (sq * sq > n) sq--;
        while ((sq + 1) * (sq + 1) <= n) sq++;
        lo.assign(sq + 1, T{}), hi.assign(n / (sq + 1) + 1, T{});
    }

    T& operator[](long long v) { return v <= sq ? lo[v] : hi[n / v]; }
    const T& operator[](long long v) const { return v <= sq ? lo[v] : hi[n / v]; }

    long long size() const { return sq + (long long)hi.size() - 1; }

    vector<long long> keys() const {  // Q_n in ascending order
        vector<long long> res;
        res.reserve(size());
        for (long long v = 1; v <= sq; v++) res.push_back(v);
        for (long long i = (long long)hi.size() - 1; i >= 1; i--) res.push_back(n / i);
        return res;
    }
};
