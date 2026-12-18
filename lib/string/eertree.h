/**
 * Title: Eertree (Palindromic Tree)
 * Description: One node per distinct palindromic substring, built online. Node 0 is the
 *   root of odd palindromes (len -1) and node 1 of even ones (len 0). par[v] is v with its
 *   outer characters removed; link[v] is its longest proper palindromic suffix.
 * Usage:
 *   Eertree<26, 'a'> et;                 // or Eertree<> et(s)
 *   int v = et.add(ch);                  // node of the longest palindromic suffix so far
 *   et.distinct();                       // number of distinct non-empty palindromes
 *   vector<long long> occ = et.occurrences();   // occurrences of each node's palindrome
 *   et.len[v];  et.link[v];  et.par[v];  et.next[v][c];  et.suffix_node[i];   // after s[0..i]
 * Complexity: O(n) amortized build (plus K ints per node); occurrences O(n).
 * Notes: Nodes are numbered in order of first appearance (by end position).
 */
#pragma once
#include <cassert>

template <int K = 26, char BASE = 'a'>
struct Eertree {
    vector<array<int, K>> next;  // 0 = absent (the odd root is nobody's child)
    vector<int> len, link, par, cnt, suffix_node, s;
    int last = 1;

    Eertree() {
        new_node(-1, 0, -1);  // odd root
        new_node(0, 0, -1);   // even root
    }
    Eertree(const string& str) : Eertree() {
        for (char ch : str) add(ch);
    }

    int add(char ch) {
        int c = ch - BASE;
        assert(0 <= c && c < K);
        s.push_back(c);
        int i = (int)s.size() - 1;
        int v = extendable(last, i);
        if (!next[v][c]) {
            int lnk = len[v] == -1 ? 1 : next[extendable(link[v], i)][c];
            int u = new_node(len[v] + 2, lnk, v);
            next[v][c] = u;
        }
        last = next[v][c];
        cnt[last]++, suffix_node.push_back(last);
        return last;
    }

    int distinct() const { return (int)len.size() - 2; }

    vector<long long> occurrences() const {
        vector<long long> occ(cnt.begin(), cnt.end());
        for (int v = (int)len.size() - 1; v >= 2; v--) occ[link[v]] += occ[v];  // links point back
        return occ;
    }

private:
    // longest palindromic suffix-node v of s[0, i) such that c v c is a suffix of s[0, i]
    int extendable(int v, int i) const {
        while (i - 1 - len[v] < 0 || s[i - 1 - len[v]] != s[i]) v = link[v];
        return v;
    }
    int new_node(int l, int lnk, int p) {
        next.emplace_back();
        next.back().fill(0);
        len.push_back(l), link.push_back(lnk), par.push_back(p), cnt.push_back(0);
        return (int)len.size() - 1;
    }
};
