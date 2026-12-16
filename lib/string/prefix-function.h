/**
 * Title: Prefix Function (KMP)
 * Description: pi[i] = length of the longest proper border (prefix that is also a suffix) of
 *   s[0, i]. kmp_search finds every occurrence of a pattern. prefix_automaton gives the KMP
 *   transitions for a small alphabet: from state j (j chars matched), reading c.
 * Usage:
 *   vector<int> pi = prefix_function(s);         // s: string or vector<int>
 *   vector<int> pos = kmp_search(text, pat);     // start indices, increasing; overlaps included
 *   auto aut = prefix_automaton(s, 26, 'a');     // aut[j][c] for j in [0, |s|], c in [0, 26)
 *   // smallest period of s: n - pi[n - 1] (a full period iff it divides n)
 * Complexity: O(n) for prefix_function, O(|text| + |pat|) for kmp_search,
 *   O(n * sigma) for prefix_automaton.
 * Notes: An empty pattern matches at every position 0..|text|.
 */
#pragma once

template <class S>
vector<int> prefix_function(const S& s) {
    int n = (int)s.size();
    vector<int> pi(n);
    for (int i = 1; i < n; i++) {
        int j = pi[i - 1];
        while (j > 0 && s[i] != s[j]) j = pi[j - 1];  // fall back to shorter borders
        if (s[i] == s[j]) j++;
        pi[i] = j;
    }
    return pi;
}

template <class S>
vector<int> kmp_search(const S& text, const S& pat) {
    int n = (int)text.size(), m = (int)pat.size();
    vector<int> res;
    if (m == 0) {
        for (int i = 0; i <= n; i++) res.push_back(i);
        return res;
    }
    vector<int> pi = prefix_function(pat);
    for (int i = 0, j = 0; i < n; i++) {  // j = number of pattern chars matched
        while (j > 0 && text[i] != pat[j]) j = pi[j - 1];
        if (text[i] == pat[j]) j++;
        if (j == m) res.push_back(i - m + 1), j = pi[j - 1];
    }
    return res;
}

// aut[j][c]: matched length after reading char (first + c) with j chars matched. State |s|
// (a full match) continues like its longest border.
template <class S>
vector<vector<int>> prefix_automaton(const S& s, int sigma, int first) {
    int n = (int)s.size();
    vector<int> pi = prefix_function(s);
    vector<vector<int>> aut(n + 1, vector<int>(sigma));
    for (int j = 0; j <= n; j++) {
        for (int c = 0; c < sigma; c++) {
            if (j < n && s[j] - first == c) aut[j][c] = j + 1;
            else aut[j][c] = j == 0 ? 0 : aut[pi[j - 1]][c];
        }
    }
    return aut;
}
