#include "test-utils.h"
#include "string/aho-corasick.h"

string rand_word(int lo, int hi, int k) {
    string w(test::rand_int(lo, hi), 'a');
    for (char& c : w) c = char('a' + test::rand_int(0, k - 1));
    return w;
}

int main() {
    for (long long it = 0; it < test::iters(2000); it++) {
        int k = test::rand_int(1, 3);
        AhoCorasick<3, 'a'> ac;
        vector<string> pats(test::rand_int(1, 8));
        for (auto& p : pats) p = rand_word(0, 5, k), ac.insert(p);
        ac.build();
        // reconstruct str(v) and check the links against the set of trie strings
        int nodes = (int)ac.parent.size();
        vector<string> str(nodes);
        set<string> in_trie = {""}, ends;
        for (auto& p : pats)
            for (size_t j = 1; j <= p.size(); j++) in_trie.insert(p.substr(0, j));
        for (auto& p : pats) ends.insert(p);
        CHECK_EQ((int)in_trie.size(), nodes);
        for (int v : ac.order) {
            if (v == 0) continue;
            int p = ac.parent[v];
            for (int c = 0; c < 3; c++)
                if (ac.go[p][c] == v) str[v] = str[p] + char('a' + c);
        }
        map<string, int> id;
        for (int v = 0; v < nodes; v++) id[str[v]] = v;
        CHECK_EQ((int)id.size(), nodes);
        auto longest_suffix = [&](const string& s, bool proper, const set<string>& in) {
            for (size_t l = s.size() - (proper ? 1 : 0); l + 1 > 0; l--)
                if (in.count(s.substr(s.size() - l))) return id.count(s.substr(s.size() - l)) ? id[s.substr(s.size() - l)] : -2;
            return -1;
        };
        for (int v = 1; v < nodes; v++) {
            CHECK_EQ(ac.link[v], longest_suffix(str[v], true, in_trie));
            CHECK_EQ(ac.out_link[v], longest_suffix(str[v], true, ends));
        }
        string text = rand_word(0, 30, k);
        int st = 0;
        for (size_t i = 0; i < text.size(); i++) {
            st = ac.step(st, text[i]);
            CHECK_EQ(st, longest_suffix(text.substr(0, i + 1), false, in_trie));
        }
        auto occ = ac.count_occurrences(text);
        for (size_t i = 0; i < pats.size(); i++) {
            long long c = 0;
            for (size_t p = 0; p + pats[i].size() <= text.size(); p++) c += text.compare(p, pats[i].size(), pats[i]) == 0;
            if (pats[i].empty()) c = (long long)text.size();  // empty pattern: once per character
            CHECK_EQ(occ[i], c);
        }
    }
    test::pass();
}
