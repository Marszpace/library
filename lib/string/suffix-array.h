/**
 * Title: Suffix Array with LCP
 * Description: sa = start indices of the suffixes in sorted order (prefix doubling with
 *   radix sort), rank = inverse of sa, lcp[i] = LCP(suffix sa[i], suffix sa[i + 1]) (Kasai).
 *   lcp_query gives the LCP of any two suffixes via a sparse table built on first use.
 * Usage:
 *   SuffixArray sf(s);                        // s: string or vector<int> (any values)
 *   sf.sa;  sf.rank;  sf.lcp;                 // lcp has size n - 1
 *   sf.lcp_query(i, j);                       // LCP of s[i..] and s[j..]
 *   // distinct substrings: n (n + 1) / 2 - sum(lcp)
 * Complexity: O(n log n) build; lcp_query O(1) after an O(n log n) first call.
 * Notes: For several strings, join them with unique separators (e.g. as a vector<int>).
 */
#pragma once
#include "ds/sparse-table.h"
#include <cassert>

struct SuffixArray {
    struct Min {
        int operator()(int a, int b) const { return min(a, b); }
    };
    int n;
    vector<int> sa, rank, lcp;
    optional<SparseTable<int, Min>> rmq;

    template <class S>
    SuffixArray(const S& s) : n((int)s.size()), sa(n), rank(n) {
        if (n == 0) return;
        // Round 0: sort by the first character.
        iota(sa.begin(), sa.end(), 0);
        sort(sa.begin(), sa.end(), [&](int a, int b) { return s[a] < s[b]; });
        for (int i = 1; i < n; i++) rank[sa[i]] = rank[sa[i - 1]] + (s[sa[i - 1]] < s[sa[i]]);
        // Round k: rank[i] orders the prefixes s[i, i + k); sort by the pair
        // (rank[i], rank[i + k]), where a missing second half sorts first.
        vector<int> tmp(n), cnt(n + 1);
        for (int k = 1; k < n && rank[sa[n - 1]] < n - 1; k <<= 1) {
            int p = 0;
            for (int i = n - k; i < n; i++) tmp[p++] = i;  // sorted by second key
            for (int i = 0; i < n; i++) {
                if (sa[i] >= k) tmp[p++] = sa[i] - k;
            }
            fill(cnt.begin(), cnt.end(), 0);  // stable counting sort by first key
            for (int i = 0; i < n; i++) cnt[rank[i] + 1]++;
            for (int i = 0; i < n; i++) cnt[i + 1] += cnt[i];
            for (int i = 0; i < n; i++) sa[cnt[rank[tmp[i]]]++] = tmp[i];
            auto key = [&](int i) { return pair(rank[i], i + k < n ? rank[i + k] : -1); };
            tmp[sa[0]] = 0;
            for (int i = 1; i < n; i++) tmp[sa[i]] = tmp[sa[i - 1]] + (key(sa[i - 1]) < key(sa[i]));
            swap(rank, tmp);
        }
        // Kasai: the LCP with the next suffix drops by at most 1 when i increases.
        lcp.assign(n - 1, 0);
        for (int i = 0, h = 0; i < n; i++) {
            if (rank[i] == n - 1) {
                h = 0;
                continue;
            }
            int j = sa[rank[i] + 1];
            while (i + h < n && j + h < n && s[i + h] == s[j + h]) h++;
            lcp[rank[i]] = h;
            if (h > 0) h--;
        }
    }

    int lcp_query(int i, int j) {
        assert(0 <= i && i < n && 0 <= j && j < n);
        if (i == j) return n - i;
        if (!rmq) rmq.emplace(lcp, Min());
        int a = rank[i], b = rank[j];
        if (a > b) swap(a, b);
        return rmq->query(a, b);
    }
};
