/**
 * Title: Aho-Corasick Automaton
 * Description: Trie of the patterns plus suffix links (longest proper suffix that is a
 *   trie node), completed into a full transition table, so scanning a text costs one
 *   lookup per character. out_link[v] skips to the nearest suffix that ends a pattern.
 * Usage:
 *   AhoCorasick<26, 'a'> ac;
 *   int id = ac.insert(pattern);           // pattern ids 0, 1, ...; ac.node_of[id] = its node
 *   ac.build();                            // once, after all inserts
 *   int st = 0;  for (char ch : text) st = ac.step(st, ch);   // node = longest suffix in trie
 *   for (int u = ac.ends[st] ? st : ac.out_link[st]; u != -1; u = ac.out_link[u]) ...
 *       // every node u ending a pattern at this position (ac.ends[u] patterns equal str(u))
 *   vector<long long> occ = ac.count_occurrences(text);       // per pattern id
 *   ac.parent[v];  ac.link[v];  ac.order;  // BFS order: parents and links come first
 * Complexity: build O(K * nodes); step O(1); count_occurrences O(|text| + nodes).
 * Notes: Memory K ints per node (26e6 ints for 1e6 nodes). Node 0 is the root.
 */
#pragma once
#include <cassert>

template <int K = 26, char BASE = 'a'>
struct AhoCorasick {
    vector<array<int, K>> go;  // trie children before build, full transitions after
    vector<int> parent, link, out_link, ends, node_of, order;

    AhoCorasick() { new_node(-1); }

    int insert(const string& s) {
        int v = 0;
        for (char ch : s) {
            int c = ch - BASE;
            assert(0 <= c && c < K);
            if (go[v][c] == -1) {
                int u = new_node(v);
                go[v][c] = u;
            }
            v = go[v][c];
        }
        ends[v]++;
        node_of.push_back(v);
        return (int)node_of.size() - 1;
    }

    void build() {
        int n = (int)go.size();
        link.assign(n, 0), out_link.assign(n, -1), order = {0};
        for (size_t h = 0; h < order.size(); h++) {
            int v = order[h];
            for (int c = 0; c < K; c++) {
                int u = go[v][c];
                int via = v == 0 ? 0 : go[link[v]][c];  // link[v] is complete already
                if (u != -1 && parent[u] == v) {  // a real trie child
                    link[u] = via;
                    out_link[u] = ends[via] ? via : out_link[via];
                    order.push_back(u);
                } else {
                    go[v][c] = via;
                }
            }
        }
    }

    int step(int v, char ch) const { return go[v][ch - BASE]; }

    vector<long long> count_occurrences(const string& text) const {
        vector<long long> hits(go.size(), 0);
        int v = 0;
        for (char ch : text) v = step(v, ch), hits[v]++;
        for (int i = (int)order.size() - 1; i > 0; i--) hits[link[order[i]]] += hits[order[i]];
        vector<long long> res;
        for (int u : node_of) res.push_back(hits[u]);
        return res;
    }

private:
    int new_node(int par) {
        go.emplace_back();
        go.back().fill(-1);
        parent.push_back(par), ends.push_back(0);
        return (int)go.size() - 1;
    }
};
