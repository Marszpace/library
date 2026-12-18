/**
 * Title: Trie (Prefix Tree)
 * Description: Multiset of strings over a K-letter alphabet starting at BASE. Every node
 *   counts the words ending there and the words passing through, which gives prefix
 *   counts, erasure and the k-th word in lexicographic order.
 * Usage:
 *   Trie<26, 'a'> tr;                     // defaults: lowercase letters
 *   tr.insert("abc");  tr.insert("ab", 3); // optional count
 *   tr.erase("abc");                      // removes one copy (must be present)
 *   tr.count("ab");                       // copies of the word
 *   tr.count_prefix("a");                 // words starting with "a"
 *   string w = tr.kth(k);                 // k-th smallest word (0-based, k < tr.size())
 *   int v = tr.find("ab");                // node id or -1; tr.nodes[v].next[c]: child or -1
 * Complexity: O(|s|) per operation; kth O(K |answer|). Memory: K ints per node.
 */
#pragma once
#include <cassert>

template <int K = 26, char BASE = 'a'>
struct Trie {
    struct Node {
        array<int, K> next;
        int end = 0, pass = 0;  // words ending here / passing through (including ending)
        Node() { next.fill(-1); }
    };
    vector<Node> nodes = {Node()};

    int size() const { return nodes[0].pass; }

    int insert(const string& s, int cnt = 1) {
        int v = 0;
        nodes[v].pass += cnt;
        for (char ch : s) {
            int c = ch - BASE;
            assert(0 <= c && c < K);
            if (nodes[v].next[c] == -1) nodes[v].next[c] = (int)nodes.size(), nodes.emplace_back();
            v = nodes[v].next[c];
            nodes[v].pass += cnt;
        }
        nodes[v].end += cnt;
        return v;
    }

    void erase(const string& s, int cnt = 1) {
        assert(count(s) >= cnt);
        int v = 0;
        nodes[v].pass -= cnt;
        for (char ch : s) v = nodes[v].next[ch - BASE], nodes[v].pass -= cnt;
        nodes[v].end -= cnt;
    }

    int find(const string& s) const {
        int v = 0;
        for (char ch : s) {
            int c = ch - BASE;
            if (c < 0 || c >= K || (v = nodes[v].next[c]) == -1) return -1;
        }
        return v;
    }
    int count(const string& s) const {
        int v = find(s);
        return v == -1 ? 0 : nodes[v].end;
    }
    int count_prefix(const string& s) const {
        int v = find(s);
        return v == -1 ? 0 : nodes[v].pass;
    }

    string kth(int k) const {
        assert(0 <= k && k < size());
        string w;
        int v = 0;
        while (true) {
            if (k < nodes[v].end) return w;  // a word ends here: it precedes its extensions
            k -= nodes[v].end;
            for (int c = 0; c < K; c++) {
                int u = nodes[v].next[c];
                if (u == -1) continue;
                if (k < nodes[u].pass) {
                    w += char(BASE + c), v = u;
                    break;
                }
                k -= nodes[u].pass;
            }
        }
    }
};
