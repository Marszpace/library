/**
 * Title: Suffix Automaton
 * Description: Minimal automaton accepting the suffixes of s; every substring is a path
 *   from state 0. A state is a class of substrings with the same end positions: its
 *   lengths are (len[link[v]], len[v]]. occ[v] = number of end positions = occurrences.
 * Usage:
 *   SuffixAutomaton<26, 'a'> sa(s);         // or: SuffixAutomaton<> sa; sa.extend(ch) ...
 *   sa.distinct_substrings();               // non-empty ones, long long
 *   sa.count_occurrences();                 // fills sa.occ (call after the last extend)
 *   sa.occurrences(t);                      // occurrences of t in s (0 if absent)
 *   int v = sa.walk(t);                     // state of t, or -1 if t is not a substring
 *   sa.longest_common_substring(t);         // {length, end position in t (exclusive)}
 *   sa.st[v].len;  sa.st[v].link;  sa.st[v].next[c];  sa.order_by_len();
 * Complexity: O(|s| K) build (at most 2|s| states), queries O(|t|).
 * Notes: For large alphabets replace array next by map<int, int>.
 */
#pragma once
#include <cassert>

template <int K = 26, char BASE = 'a'>
struct SuffixAutomaton {
    struct State {
        int len = 0, link = -1;
        array<int, K> next;
        State() { next.fill(-1); }
    };
    vector<State> st = {State()};
    vector<long long> occ;  // after count_occurrences
    vector<char> is_clone = {0};
    int last = 0;

    SuffixAutomaton() = default;
    SuffixAutomaton(const string& s) {
        st.reserve(2 * s.size() + 1);
        for (char ch : s) extend(ch);
    }

    void extend(char ch) {
        int c = ch - BASE;
        assert(0 <= c && c < K);
        int cur = add_state(st[last].len + 1, false), p = last;
        last = cur;
        while (p != -1 && st[p].next[c] == -1) st[p].next[c] = cur, p = st[p].link;
        if (p == -1) {
            st[cur].link = 0;
            return;
        }
        int q = st[p].next[c];
        if (st[p].len + 1 == st[q].len) {
            st[cur].link = q;
            return;
        }
        // split q: the clone keeps the shorter strings of q's class
        int clone = add_state(st[p].len + 1, true);
        st[clone].next = st[q].next, st[clone].link = st[q].link;
        while (p != -1 && st[p].next[c] == q) st[p].next[c] = clone, p = st[p].link;
        st[q].link = st[cur].link = clone;
    }

    long long distinct_substrings() const {
        long long total = 0;
        for (int v = 1; v < (int)st.size(); v++) total += st[v].len - st[st[v].link].len;
        return total;
    }

    vector<int> order_by_len() const {  // counting sort; longer states last
        int n = (int)st.size(), mx = st[last].len;
        vector<int> cnt(mx + 2, 0), order(n);
        for (auto& x : st) cnt[x.len + 1]++;
        for (int i = 1; i <= mx + 1; i++) cnt[i] += cnt[i - 1];
        for (int v = 0; v < n; v++) order[cnt[st[v].len]++] = v;
        return order;
    }

    void count_occurrences() {
        occ.assign(st.size(), 0);
        for (int v = 1; v < (int)st.size(); v++) occ[v] = !is_clone[v];
        auto order = order_by_len();
        for (int i = (int)order.size() - 1; i > 0; i--) occ[st[order[i]].link] += occ[order[i]];
    }

    int walk(const string& t) const {
        int v = 0;
        for (char ch : t) {
            int c = ch - BASE;
            if (c < 0 || c >= K || (v = st[v].next[c]) == -1) return -1;
        }
        return v;
    }
    long long occurrences(const string& t) const {
        assert(occ.size() == st.size());  // call count_occurrences() first
        int v = walk(t);
        return v == -1 ? 0 : t.empty() ? (long long)st[last].len + 1 : occ[v];
    }

    pair<int, int> longest_common_substring(const string& t) const {
        int v = 0, l = 0, best = 0, end = 0;
        for (int i = 0; i < (int)t.size(); i++) {
            int c = t[i] - BASE;
            if (c < 0 || c >= K) {
                v = 0, l = 0;
                continue;
            }
            while (v && st[v].next[c] == -1) v = st[v].link, l = st[v].len;
            if (st[v].next[c] != -1) v = st[v].next[c], l++;
            if (l > best) best = l, end = i + 1;
        }
        return {best, end};
    }

private:
    int add_state(int len, bool clone) {
        st.emplace_back();
        st.back().len = len;
        is_clone.push_back(clone);
        return (int)st.size() - 1;
    }
};
